/*
 * E89 Pedagogical & Technical Lab
 * project: clavardage
 * created on:  2026-06-04 - 12:42 +0200
 * 1st author:  emma.ploton
 * description: logout cmd
 */

#include <poll.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdio.h>
#include "header.h"
#include "struct_client.h"
#include "stu.h"

int logout(struct cmd_args *args)
{
    int fd;
    int last;

    fd = args->ctx->fds[args->client_id].fd;
    last = args->ctx->connected_clients;
    stu_dprintf(fd, "%s\n", "Successfully exited");
    close(fd);
    args->ctx->fds[args->client_id] = args->ctx->fds[last];
    args->client_data[args->client_id] = args->client_data[last];
    args->ctx->fds[last].fd = -1;
    args->ctx->fds[last].events = 0;
    args->ctx->fds[last].revents = 0;
    args->ctx->connected_clients -= 1;
    return 1;
}
