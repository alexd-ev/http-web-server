#pragma once

#include "platform.h"

// Initialises a TCP socket bound to the given port and returns the file descriptor
socket_t init_server(uint16_t port);

// Runs the infinite loop accepting and passing clients to the HTTP handler
void run_server(socket_t server_fd);
