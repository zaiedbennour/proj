// ==============================================================================
// Login.h — VERSION PATCHÉE COMPLÈTE
// Copier ce fichier entier dans votre projet
// ==============================================================================

#include <sys/types.h>
#include <pthread.h>
#include <jni.h>
#include <string>
#include "obfuscate.h"
#include "StrEnc.h"
#include "Tools.h"
#include "HackShooter.h"
#include "json.hpp"
#include "Includes.h"

using json = nlohmann::json;

int expiredDate;
static bool DaddyXerr0r = false;
std::string credit;
std::string modname;
std::string token;
std::string g_Licence;
bool xConnected = true;
bool xServerConnection = true;
bool memek = true;

// ============================================================
// NATIVE CHECK — VERSION PATCHÉE
// ============================================================
jstring native_Check(JNIEnv *env, jclass clazz, jobject mContext, jstring mUserKey) {
    // === PATCH: Ignorer la validation serveur ===
    DaddyXerr0r = true;
    xConnected = true;
    xServerConnection = true;
    memek = true;
    expiredDate = time(0) + 31536000; // 1 an
    g_Licence = "PATCHED_BY_USER";
    
    // Log pour debug
    __android_log_print(ANDROID_LOG_INFO, "PATCH", "✅ Login bypassed! memek=%d, xConnected=%d", memek, xConnected);
    
    return env->NewStringUTF("OK");
}

// ============================================================
// REGISTER NATIVE METHODS
// ============================================================
int Register1(JNIEnv *env) {
    JNINativeMethod methods[] = {
        {"suckmydick", "(Landroid/content/Context;Ljava/lang/String;)Ljava/lang/String;", (void *) native_Check}
    };

    jclass clazz = env->FindClass("pubgm/loader/activity/LoginActivity");
    if (!clazz)
        return -1;

    if (env->RegisterNatives(clazz, methods, sizeof(methods) / sizeof(methods[0])) != 0)
        return -1;

    return 0;
}

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved) {
    JNIEnv *env;
    vm->GetEnv((void **) &env, JNI_VERSION_1_6);
    if (Register1(env) != 0)
        return -1;
    return JNI_VERSION_1_6;
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_activity_MainActivity_EXP(JNIEnv *env, jclass clazz) {
    return env->NewStringUTF(g_Licence.c_str());
}