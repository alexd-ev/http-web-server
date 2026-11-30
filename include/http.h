#pragma once

#include "platform.h"

// Reads the raw request from client_fd, routes it, and sends back an HTTP response
void handle_client(socket_t client_fd);
