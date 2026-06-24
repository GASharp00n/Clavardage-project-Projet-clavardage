/*
 * E89 Pedagogical & Technical Lab
 * project: clavardage
 * created on:  2026-05-28 - 14:41 +0200
 * 1st author:  armand.bassin
 * description: criterion test accept full
 */
#include <criterion/criterion.h>
#include <netinet/in.h>
#include <poll.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include "header_for_tests.h"

int accept_new_client(int server_sock, struct server_ctx *ctx,
                      struct client_state *client_data);

Test(accept_new_client, rejects_when_server_is_full)
{
    struct sockaddr_in addr;
    struct pollfd fds[4];
    struct client_state client_data[4];
    struct server_ctx ctx;
    int srv;
    int client;
    int ret;

    srv = setup_listening_socket(&addr);
    cr_assert_neq(srv, -1, "server socket setup failed");
    client = socket(AF_INET, SOCK_STREAM, 0);
    connect(client, (struct sockaddr *) &addr, sizeof(addr));
    ctx.fds = fds;
    ctx.connected_clients = 1;
    ctx.max_clients = 1;
    ret = accept_new_client(srv, &ctx, client_data);
    cr_assert_eq(ret, -1, "should return -1 when server is full");
    cr_assert_eq(ctx.connected_clients, 1, "connected_clients should be unchanged");
    close(client);
    close(srv);
}
