/*
 * E89 Pedagogical & Technical Lab
 * project: chat
 * created on:  2026-05-28 - 14:30 +0200
 * 1st author:  armand.bassin
 * description: criterion test fallback
 */

#include <criterion/criterion.h>
#include <netinet/in.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include "header.h"

Test(fallback, returns_requested_port_when_free)
{
    struct sockaddr_in addr;
    int sock;
    int result;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    cr_assert_neq(sock, -1, "socket() failed");
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    result = fallback(48123, &addr, sock);
    cr_assert_eq(result, 48123,
        "fallback should return the requested port when free");
    close(sock);
}

Test(fallback, increments_port_when_busy)
{
    struct sockaddr_in addr_busy;
    struct sockaddr_in addr_test;
    int sock_busy;
    int sock_test;
    int bind_result;
    int port_used;

    sock_busy = socket(AF_INET, SOCK_STREAM, 0);
    sock_test = socket(AF_INET, SOCK_STREAM, 0);
    memset(&addr_busy, 0, sizeof(addr_busy));
    addr_busy.sin_family = AF_INET;
    addr_busy.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr_busy.sin_port = htons(48200);
    bind_result = bind(sock_busy,
        (struct sockaddr *) &addr_busy, sizeof(addr_busy));
    cr_assert_eq(bind_result, 0, "pre-bind on 48200 should succeed");
    memset(&addr_test, 0, sizeof(addr_test));
    addr_test.sin_family = AF_INET;
    addr_test.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    port_used = fallback(48200, &addr_test, sock_test);
    cr_assert_gt(port_used, 48200, "fallback should increment busy port");
    close(sock_busy);
    close(sock_test);
}
