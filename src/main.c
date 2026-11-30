#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "platform.h"
#include "server.h"

int main() {
    if (platform_init() != 0) {
        fprintf(stderr, "Failed to initialise networking.\n");
        return EXIT_FAILURE;
    }

    const uint16_t PORT = 8080;
    socket_t server_fd = init_server(PORT);
    if (!IS_VALID_SOCKET(server_fd)) {
        platform_cleanup();
        return EXIT_FAILURE;
    }

    printf("Server listening on http://localhost:%d\n", PORT);
    run_server(server_fd);

    CLOSE_SOCKET(server_fd);
    platform_cleanup();
}
