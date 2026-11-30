#include <stdio.h>
#include "server.h"
#include "http.h"

socket_t init_server(uint16_t port) {
    socket_t server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (!IS_VALID_SOCKET(server_fd)) {
        perror("Socket creation failed");
        return INVALID_SOCKET;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in address = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(port)
    };

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        CLOSE_SOCKET(server_fd);
        return INVALID_SOCKET;
    }

    if (listen(server_fd, 10) < 0) {
        perror("Listen failed");
        CLOSE_SOCKET(server_fd);
        return INVALID_SOCKET;
    }

    return server_fd;
}

void run_server(socket_t server_fd) {
    struct sockaddr_in client_addr = { };
    socklen_t addrlen = sizeof(client_addr);

    while (1) {
        socket_t client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &addrlen);
        if (!IS_VALID_SOCKET(client_fd)) {
            perror("Accept failed");
            continue;
        }

        handle_client(client_fd);
        CLOSE_SOCKET(client_fd);
    }
}
