// ==============================================================================
// Main.cpp — VERSION FINALE AVEC PROTECTION CONTRE LES CRASH
// ==============================================================================

#include <pthread.h>
#include <jni.h>
#include <string>
#include <unistd.h>
#include "ESP.h"
#include "Hacks.h"
#include "StructOffsets.h"
#include "OtherOffset.h"

ESP espOverlay;
int type = 1, utype = 2;

uintptr_t g_libUE4 = 0;
uintptr_t g_libanogs = 0;
bool offsetsInitialized = false;
bool daemonStarted = false;
bool acceptThreadRunning = false;
pthread_t acceptThread;

// ============================================================
// THREAD POUR ACCEPT() — AVEC PROTECTION
// ============================================================
void* AcceptThread(void* arg) {
    __android_log_print(ANDROID_LOG_INFO, "DAEMON", "⏳ Thread accept: en attente de connexion...");
    
    // Timeout pour éviter le blocage infini
    struct timeval timeout;
    timeout.tv_sec = 10;
    timeout.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    
    if (Accept()) {
        __android_log_print(ANDROID_LOG_INFO, "DAEMON", "✅ Thread accept: client connecté! fd=%d", clientD);
        daemonStarted = true;
    } else {
        __android_log_print(ANDROID_LOG_ERROR, "DAEMON", "❌ Thread accept: échec (timeout ou erreur)");
        daemonStarted = false;
    }
    
    acceptThreadRunning = false;
    return nullptr;
}

// ============================================================
// DÉMARRER LE DAEMON — AVEC PROTECTION
// ============================================================
void StartDaemon() {
    // Éviter les double démarrages
    if (daemonStarted) {
        __android_log_print(ANDROID_LOG_INFO, "DAEMON", "✅ Daemon déjà démarré");
        return;
    }
    
    if (acceptThreadRunning) {
        __android_log_print(ANDROID_LOG_INFO, "DAEMON", "⏳ Thread accept déjà en cours");
        return;
    }
    
    __android_log_print(ANDROID_LOG_INFO, "DAEMON", "🔄 Démarrage du daemon...");
    
    // Protection: fermer tout socket existant
    Close();
    sleep(1);
    
    // Créer le socket
    if (!Create()) {
        __android_log_print(ANDROID_LOG_ERROR, "DAEMON", "❌ Échec de création");
        return;
    }
    __android_log_print(ANDROID_LOG_INFO, "DAEMON", "✅ Socket créé: %d", sock);
    
    // Binder
    if (!Bind()) {
        __android_log_print(ANDROID_LOG_ERROR, "DAEMON", "❌ Échec de bind");
        Close();
        return;
    }
    __android_log_print(ANDROID_LOG_INFO, "DAEMON", "✅ Bind réussi");
    
    // Écouter
    if (!Listen()) {
        __android_log_print(ANDROID_LOG_ERROR, "DAEMON", "❌ Échec de listen");
        Close();
        return;
    }
    __android_log_print(ANDROID_LOG_INFO, "DAEMON", "✅ Listen réussi");
    
    // Lancer Accept() dans un thread séparé
    acceptThreadRunning = true;
    if (pthread_create(&acceptThread, nullptr, AcceptThread, nullptr) != 0) {
        __android_log_print(ANDROID_LOG_ERROR, "DAEMON", "❌ Échec création thread");
        acceptThreadRunning = false;
        Close();
        return;
    }
    pthread_detach(acceptThread);
    
    __android_log_print(ANDROID_LOG_INFO, "DAEMON", "✅ Daemon démarré (thread accept en arrière-plan)");
}

// ============================================================
// INITIALISATION DES OFFSETS
// ============================================================
void InitOffsets() {
    if (offsetsInitialized) return;
    
    __android_log_print(ANDROID_LOG_INFO, "OFFSETS", "🔍 Recherche des librairies...");
    
    g_libUE4 = Tools::GetBaseAddress("libUE4.so");
    g_libanogs = Tools::GetBaseAddress("libanogs.so");
    
    if (g_libUE4 == 0 || g_libanogs == 0) {
        __android_log_print(ANDROID_LOG_ERROR, "OFFSETS", "❌ Librairies non trouvées! Attends que PUBG soit chargé.");
        return;
    }
    
    OffsetsAllBt64::GameType64(1);
    
    offsetsInitialized = true;
    
    __android_log_print(ANDROID_LOG_INFO, "OFFSETS", "✅ libUE4: 0x%lX", g_libUE4);
    __android_log_print(ANDROID_LOG_INFO, "OFFSETS", "✅ libanogs: 0x%lX", g_libanogs);
    __android_log_print(ANDROID_LOG_INFO, "OFFSETS", "✅ GWorld: 0x%lX", OffsetsGame::GWorld);
    __android_log_print(ANDROID_LOG_INFO, "OFFSETS", "✅ Health: 0x%lX", OffsetsAll64::Health);
    __android_log_print(ANDROID_LOG_INFO, "OFFSETS", "✅ TeamID: 0x%lX", OffsetsAll64::TeamID);
}

/* ================ JNI FUNCTIONS =========================*/

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_material_LoginActivity_GetKey(JNIEnv *env, jclass thiz) {
    return env->NewStringUTF(OBFUSCATE("@ITS_EVILxOP"));
}

// ===== DESSIN DE L'OVERLAY =====
extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_Overlay_DrawOn(JNIEnv *env, jclass , jobject espView, jobject canvas) {
    // Initialiser les offsets
    InitOffsets();
    
    // Démarrer le daemon si pas encore fait
    StartDaemon();
    
    espOverlay = ESP(env, espView, canvas);
    if (espOverlay.isValid()){
        DrawESP(espOverlay, espOverlay.getWidth(), espOverlay.getHeight());
    }
}

// ===== FERMETURE =====
extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_Overlay_Close(JNIEnv *, jobject) {
    __android_log_print(ANDROID_LOG_INFO, "DAEMON", "🔴 Fermeture de l'overlay");
    Close();
    daemonStarted = false;
    acceptThreadRunning = false;
    options.openState = -1;
    options.aimBullet = -1;
    options.aimT = -1;
}

// ===== GET READY (utilisé par l'UI) =====
extern "C" JNIEXPORT jboolean JNICALL
Java_pubgm_loader_floating_Overlay_getReady(JNIEnv *, jobject thiz, jint nameofgame) {
    __android_log_print(ANDROID_LOG_INFO, "DAEMON", "🔄 getReady appelé");
    
    int sockCheck = 1;

    if (!Create()) {
        __android_log_print(ANDROID_LOG_ERROR, "DAEMON", "❌ getReady: Create échoué");
        return false;
    }
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &sockCheck, sizeof(int));
    if (!Bind()) {
        __android_log_print(ANDROID_LOG_ERROR, "DAEMON", "❌ getReady: Bind échoué");
        return false;
    }

    if (!Listen()) {
        __android_log_print(ANDROID_LOG_ERROR, "DAEMON", "❌ getReady: Listen échoué");
        return false;
    }
    
    // Accept() dans un thread pour ne pas bloquer
    acceptThreadRunning = true;
    if (pthread_create(&acceptThread, nullptr, AcceptThread, nullptr) != 0) {
        __android_log_print(ANDROID_LOG_ERROR, "DAEMON", "❌ getReady: échec création thread");
        acceptThreadRunning = false;
        return false;
    }
    pthread_detach(acceptThread);
    
    __android_log_print(ANDROID_LOG_INFO, "DAEMON", "✅ getReady: succès");
    return true;
}

/* ============================================================
   TOGGLES — Aimbot
   ============================================================ */

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_ToggleAim_ToggleAim(JNIEnv *, jobject thiz, jboolean value) {
    if (value)
        options.openState = 0;
    else
        options.openState = -1;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_ToggleBullet_ToggleBullet(JNIEnv *, jobject thiz, jboolean value) {
    if (value)
        options.aimBullet = 0;
    else
        options.aimBullet = -1;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_ToggleSimulation_ToggleSimulation(JNIEnv *, jobject thiz, jboolean value) {
    if (value)
        options.aimT = 0;
    else
        options.aimT = -1;
}

/* ============================================================
   SETTINGS — ESP
   ============================================================ */

extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_SettingValue(JNIEnv *, jobject, jint code, jboolean jboolean1) {
    switch ((int) code) {
        case 2: isPlayerLine = jboolean1; break;
        case 3: isPlayerBox = jboolean1; break;
        case 4: isSkeleton = jboolean1; break;
        case 5: isPlayerDistance = jboolean1; break;
        case 6: isPlayerHealth = jboolean1; break;
        case 7: isPlayerName = jboolean1; break;
        case 8: isPlayerHead = jboolean1; break;
        case 9: is360Alertv2 = jboolean1; break;
        case 10: isPlayerWeapon = jboolean1; break;
        case 11: isGrenadeWarning = jboolean1; break;
        case 12: break;
        case 13: break;
        case 14: break;
        case 15: options.ignoreAi = jboolean1; break;
        case 16: isPlayerWeaponIcon = jboolean1; break;
    }
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_SettingAim(JNIEnv *env, jobject thiz, jint setting_code, jboolean value) {
    switch ((int) setting_code) {
        case 1: options.openState = -1; break;
        case 2: options.aimBullet = -1; break;
        case 3: options.pour = value; break;
        case 4: options.ignoreBot = value; break;
        case 5: options.InputInversion = value; break;
        case 6: options.tracingStatus = value; break;
    }
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_SettingMemory(JNIEnv *env, jobject thiz, jint setting_code, jboolean value) {
    switch ((int) setting_code) {
        case 1: otherFeature.LessRecoil = value; break;
        case 2: otherFeature.SmallCrosshair = value; break;
        case 3: otherFeature.Aimbot = value; break;
        case 4: otherFeature.WideView = value; break;
    }
}

/* ============================================================
   SETTINGS — Sliders
   ============================================================ */

extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_Range(JNIEnv *, jobject, jint range) {
    options.aimingRange = 1 + range;
}

extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_distances(JNIEnv *, jobject, jint distances) {
    options.aimingDist = distances;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_recoil(JNIEnv *env, jobject thiz, jint recoil) {
    options.recCompe = recoil;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_recoil2(JNIEnv *env, jobject thiz, jint recoil) {
    options.recCompe1 = recoil;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_recoil3(JNIEnv *env, jobject thiz, jint recoil) {
    options.recCompe2 = recoil;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_Bulletspeed(JNIEnv *env, jobject thiz, jint bulletspeed) {
    options.aimingSpeed = bulletspeed;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_AimingSpeed(JNIEnv *env, jobject thiz, jint aimingspeed) {
    options.touchSpeed = aimingspeed;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_Smoothness(JNIEnv *env, jobject thiz, jint smoothness) {
    options.Smoothing = smoothness;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_TouchSize(JNIEnv *env, jobject thiz, jint touchsize) {
    options.touchSize = touchsize;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_TouchPosX(JNIEnv *env, jobject thiz, jint touchposx) {
    options.touchX = touchposx;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_TouchPosY(JNIEnv *env, jobject thiz, jint touchposy) {
    options.touchY = touchposy;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_WideView(JNIEnv *env, jobject thiz, jint wideview) {
    otherFeature.WideView = wideview;
}

extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_Target(JNIEnv *, jobject, jint target) {
    options.aimbotmode = target;
}

extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_AimWhen(JNIEnv *, jobject, jint state) {
    options.aimingState = state;
}

extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_AimBy(JNIEnv *, jobject, jint aimby) {
    options.priority = aimby;
}

extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_RadarSize(JNIEnv *, jobject, jint size) {
    request.radarSize = size;
}

/* ============================================================
   MAIN ACTIVITY — Divers
   ============================================================ */

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_material_MainActivity_Telegram(JNIEnv *env, jobject thiz) {
    return env->NewStringUTF(OBFUSCATE(""));
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_server_ApiServer_getOwner(JNIEnv *env, jclass clazz) {
    return env->NewStringUTF(OBFUSCATE("http:/t.me/"));
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_server_ApiServer_getTelegram(JNIEnv *env, jclass clazz) {
    return env->NewStringUTF(OBFUSCATE(""));
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_server_ApiServer_getGrup(JNIEnv *env, jclass clazz) {
    return env->NewStringUTF(OBFUSCATE(""));
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_server_ApiServer_FixCrash(JNIEnv *env, jclass clazz) {
    return env->NewStringUTF(OBFUSCATE(""));
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_server_ApiServer_mainURL(JNIEnv *env, jclass clazz) {
    return env->NewStringUTF(OBFUSCATE("https://github.com/ITS_EVILxOP/sharp/releases/download/Kentos/assets.zip"));
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_Component_DownloadZip_pw(JNIEnv *env, jobject thiz) {
    return env->NewStringUTF(OBFUSCATE(""));
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_server_ApiServer_URLJSON(JNIEnv *env, jclass clazz) {
    return env->NewStringUTF(OBFUSCATE(""));
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_server_ApiServer_ApiKeyBox(JNIEnv *env, jclass clazz) {
    return env->NewStringUTF(OBFUSCATE("M3W0RPSJA67GJS37"));
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_server_ApiServer_activity(JNIEnv *env, jclass clazz) {
    return env->NewStringUTF(OBFUSCATE("pubgm.loader.activity.LoginActivity"));
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_server_ApiServer_Newfix(JNIEnv *env, jclass clazz) {
    return env->NewStringUTF(OBFUSCATE("https://github.com/rayansyed77/sharp/releases/download/Kentos/assets.zip"));
}

/* ============================================================
   SKIN HACK
   ============================================================ */

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_SkinHack(JNIEnv *env, jobject thiz, jint setting_code) {
    switch ((int) setting_code) {
        case 1: otherFeature.clothes = 1; break;
        case 2: otherFeature.clothes = 2; break;
        case 3: otherFeature.clothes = 3; break;
        case 4: otherFeature.clothes = 4; break;
        case 5: otherFeature.clothes = 5; break;
        case 6: otherFeature.clothes = 6; break;
        case 7: otherFeature.clothes = 7; break;
    }
}

/* ============================================================
   CHECK APP SIGNATURE
   ============================================================ */

extern "C"
JNIEXPORT jboolean JNICALL
Java_pubgm_loader_activity_MainActivity_checkAppSignature(JNIEnv *env, jobject thiz, jstring key) {
    const char* receivedKey = env->GetStringUTFChars(key, 0);
    const char* expectedKey = OBFUSCATE("@ITS_EVILxOP");
    bool result = (strcmp(receivedKey, expectedKey) == 0);
    env->ReleaseStringUTFChars(key, receivedKey);
    if (!result) {
        // Forcer un crash si signature invalide
        *((int*)0) = 0;
    }
    return result;
}

/* ============================================================
   FONCTIONS DE FORCE (appelables depuis Java)
   ============================================================ */

// ===== FORCER L'ESP =====
extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_ForceEnable(JNIEnv* env, jobject thiz) {
    DaddyXerr0r = true;
    xConnected = true;
    xServerConnection = true;
    memek = true;
    __android_log_print(ANDROID_LOG_INFO, "PATCH", "✅ Force Enable: ALL TRUE");
}

// ===== REDÉMARRER LE DAEMON =====
extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_RestartDaemon(JNIEnv* env, jobject thiz) {
    __android_log_print(ANDROID_LOG_INFO, "DAEMON", "🔄 Redémarrage forcé du daemon...");
    Close();
    daemonStarted = false;
    acceptThreadRunning = false;
    sleep(1);
    StartDaemon();
}

// ===== VÉRIFIER L'ÉTAT DU DAEMON =====
extern "C" JNIEXPORT jboolean JNICALL
Java_pubgm_loader_floating_FloatService_IsDaemonRunning(JNIEnv* env, jobject thiz) {
    return daemonStarted && clientD > 0;
}

// ===== DÉMARRER LE DAEMON DEPUIS JAVA =====
extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_StartDaemon(JNIEnv* env, jobject thiz) {
    __android_log_print(ANDROID_LOG_INFO, "DAEMON", "🔄 StartDaemon appelé depuis Java");
    InitOffsets();
    StartDaemon();
}