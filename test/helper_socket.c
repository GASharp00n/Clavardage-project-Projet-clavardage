#include <criterion/criterion.h>
#include <netinet/in.h>
#include <poll.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include "struct_client.h"
#include "header_for_tests.h"

int setup_listening_socket(struct sockaddr_in *addr_out)
{
    int srv;
    socklen_t addr_len;

    srv = socket(AF_INET, SOCK_STREAM, 0);
    memset(addr_out, 0, sizeof(*addr_out));
    addr_out->sin_family = AF_INET;
    addr_out->sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr_out->sin_port = htons(0);
    bind(srv, (struct sockaddr *) addr_out, sizeof(*addr_out));
    listen(srv, 4);
    addr_len = sizeof(*addr_out);
    getsockname(srv, (struct sockaddr *) addr_out, &addr_len);
    return srv;
}

void setup_args(struct cmd_args *args, struct server_ctx *ctx,
                struct pollfd *fds, struct client_state *data)
{
    ctx->fds = fds;
    ctx->connected_clients = 2;
    ctx->max_clients = 2;
    args->i = 0;
    args->ctx = ctx;
    args->client_data = data;
    args->client_id = 1;
}
