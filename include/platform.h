#pragma once

#ifdef _WIN32
    #define _CRT_SECURE_NO_WARNINGS
    #include <winsock2.h>
    #include <ws2tcpip.h>
    typedef SOCKET socket_t;
    #define CLOSE_SOCKET(s) closesocket(s)
    #define IS_VALID_SOCKET(s) ((s) != INVALID_SOCKET)
    #define SOCKET_READ(s, buf, len) recv((s), (buf), (int)(len), 0)
#else
    #include <unistd.h>
    #include <arpa/inet.h>
    #include <sys/socket.h>
    typedef int socket_t;
    #define INVALID_SOCKET (-1)
    #define CLOSE_SOCKET(s) close(s)
    #define IS_VALID_SOCKET(s) ((s) >= 0)
    #define SOCKET_READ(s, buf, len) read((s), (buf), (len))
#endif

int platform_init();
void platform_cleanup();
// Guarantees all bytes are sent
int8_t socket_send_all(socket_t sock, const char* buf, size_t len);
