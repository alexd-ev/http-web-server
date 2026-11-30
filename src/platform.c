#include "platform.h"

int platform_init() {
#ifdef _WIN32
    WSADATA wsa;
    return WSAStartup(MAKEWORD(2, 2), &wsa);
#else
    return 0;
#endif
}

void platform_cleanup() {
#ifdef _WIN32
    WSACleanup();
#endif
}

int8_t socket_send_all(socket_t sock, const char* buf, size_t len) {
    size_t total_sent = 0;

    while (total_sent < len) {
#ifdef _WIN32
        int sent = send(sock, buf + total_sent, (int)(len - total_sent), 0);
#else
        ssize_t sent = send(sock, buf + total_sent, len - total_sent, 0);
#endif
        if (sent <= 0) {
            return -1; // Connection closed or error occurred
        }
        total_sent += (size_t)sent;
    }

    return 0;
}
