#include <stdio.h>
#include <string.h>
#include "http.h"

enum { BUFFER_SIZE = 4096 };

static void send_response(socket_t client_fd, const char* status, const char* body) {
    char response[BUFFER_SIZE];
    int length = snprintf(response, sizeof(response),
        "HTTP/1.1 %s\r\n"
        "Content-Type: text/html; charset=UTF-8\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n"
        "\r\n"
        "%s",
        status, strlen(body), body);

    if (length > 0 && (size_t)length < sizeof(response)) {
        if (socket_send_all(client_fd, response, (size_t)length) < 0) {
            perror("Failed to send full response");
        }
    }
}

void handle_client(socket_t client_fd) {
    char buffer[BUFFER_SIZE] = { 0 };
    int bytes_read = (int)SOCKET_READ(client_fd, buffer, sizeof(buffer) - 1);
    if (bytes_read <= 0) {
        return;
    }

    // Extract HTTP method and path (e.g., "GET /about HTTP/1.1")
    char method[16] = { 0 };
    char path[256] = { 0 };
    if (sscanf(buffer, "%15s %255s", method, path) != 2) {
        send_response(client_fd, "400 Bad Request", "<h1>400 Bad Request</h1>");
        return;
    }

    printf("[%s] %s\n", method, path);

    if (strcmp(path, "/") == 0) {
        send_response(client_fd, "200 OK", "<h1>Home Page</h1><p>Welcome to this C server!</p>");
    }
    else if (strcmp(path, "/about") == 0) {
        send_response(client_fd, "200 OK", "<h1>About</h1><p>Built with clean C modules.</p>");
    }
    else {
        send_response(client_fd, "404 Not Found", "<h1>404 Not Found</h1><p>Page does not exist.</p>");
    }
}
