#ifndef HEADER_FOR_TESTS_H_
#define HEADER_FOR_TESTS_H_

#include <netinet/in.h>
#include <poll.h>
#include "struct_client.h"

int setup_listening_socket(struct sockaddr_in *addr);
void setup_args(struct cmd_args *args, struct server_ctx *ctx,
                struct pollfd *fds, struct client_state *data);

#endif
