// ==============================================================================
// socket.h — Version avec sécurité
// ==============================================================================

#ifndef REPUBLIC_CHEAT_IMPORTANT_SOCKET_H
#define REPUBLIC_CHEAT_IMPORTANT_SOCKET_H

#include "import.h"
#include <android/log.h>

#define SOCKET_NAME "\0XT"
#define BACKLOG 8

int sock = -1;
int clientD = -1;
sockaddr_un addr_server;
char socket_name[108];

// ===== LOGS =====
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "SOCKET", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "SOCKET", __VA_ARGS__)

// ===== CRÉATION =====
int Create() {
    if (sock > 0) {
        LOGI("Socket déjà créé: %d", sock);
        return 1;
    }
    
    sock = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock < 0) {
        LOGE("❌ Échec socket: %s", strerror(errno));
        return 0;
    }
    
    LOGI("✅ Socket créé: %d", sock);
    return 1;
}

// ===== BIND =====
int Bind() {
    // Supprimer l'ancien socket
    unlink("/data/local/tmp/XT");
    
    memset(socket_name, 0, sizeof(socket_name));
    memcpy(&socket_name[0], "\0", 1);
    strcpy(&socket_name[1], SOCKET_NAME);

    memset(&addr_server, 0, sizeof(addr_server));
    addr_server.sun_family = AF_UNIX;
    strncpy(addr_server.sun_path, socket_name, sizeof(addr_server.sun_path) - 1);
    
    int result = bind(sock, (struct sockaddr *) &addr_server, sizeof(addr_server));
    if (result < 0) {
        LOGE("❌ Bind échoué: %s", strerror(errno));
        close(sock);
        sock = -1;
        return 0;
    }
    
    LOGI("✅ Bind réussi: %s", socket_name);
    return 1;
}

// ===== LISTEN =====
int Listen() {
    if (listen(sock, BACKLOG) < 0) {
        LOGE("❌ Listen échoué: %s", strerror(errno));
        close(sock);
        sock = -1;
        return 0;
    }
    
    LOGI("✅ Listen réussi");
    return 1;
}

// ===== ACCEPT =====
int Accept() {
    if (clientD > 0) {
        LOGI("Client déjà connecté: %d", clientD);
        return 1;
    }
    
    clientD = accept(sock, nullptr, nullptr);
    if (clientD < 0) {
        LOGE("❌ Accept échoué: %s", strerror(errno));
        return 0;
    }
    
    LOGI("✅ Client connecté: %d", clientD);
    return 1;
}

// ===== FERMETURE SÉCURISÉE =====
void Close() {
    if (clientD > 0) {
        close(clientD);
        clientD = -1;
        LOGI("🔴 Client fermé");
    }
    if (sock > 0) {
        close(sock);
        sock = -1;
        LOGI("🔴 Socket fermé");
    }
    unlink("/data/local/tmp/XT");
}

// ===== ENVOI =====
int sendData(void *inData, size_t size) {
    if (clientD <= 0) {
        LOGE("❌ sendData: client non connecté");
        return 0;
    }
    
    char *buffer = (char *) inData;
    int numSent = 0;

    while (size > 0) {
        do {
            numSent = write(clientD, buffer, size);
        } while (numSent == -1 && EINTR == errno);

        if (numSent <= 0) {
            LOGE("❌ sendData échoué: %s", strerror(errno));
            return numSent;
        }

        size -= numSent;
        buffer += numSent;
    }
    return 1;
}

// ===== ENVOI AVEC LONGUEUR =====
int send(void* inData, size_t size) {
    if (clientD <= 0) {
        LOGE("❌ send: client non connecté");
        return 0;
    }
    
    uint32_t length = htonl(size);
    if (sendData(&length, sizeof(uint32_t)) <= 0) {
        return 0;
    }
    return sendData(inData, size) > 0;
}

// ===== RÉCEPTION =====
int recvData(void *outData, size_t size) {
    if (clientD <= 0) {
        LOGE("❌ recvData: client non connecté");
        return 0;
    }
    
    char *buffer = (char *) outData;
    int numReceived = 0;

    while (size > 0) {
        do {
            numReceived = read(clientD, buffer, size);
        } while (numReceived == -1 && EINTR == errno);

        if (numReceived <= 0) {
            LOGE("❌ recvData échoué: %s", strerror(errno));
            return numReceived;
        }

        size -= numReceived;
        buffer += numReceived;
    }
    return 1;
}

// ===== RÉCEPTION AVEC LONGUEUR =====
size_t receive(void* outData) {
    if (clientD <= 0) {
        LOGE("❌ receive: client non connecté");
        return 0;
    }
    
    uint32_t length = 0;
    if (recvData(&length, sizeof(uint32_t)) <= 0) {
        return 0;
    }
    length = ntohl(length);
    if (recvData(outData, length) <= 0) {
        return 0;
    }
    return length;
}

#endif