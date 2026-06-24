/*
 * E89 Pedagogical & Technical Lab
 * project: clavardage
 * created on:  2026-06-01 - 13:38 +0200
 * 1st author:  emma.ploton
 * description: cmd kick
 */

#include <poll.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include "header.h"
#include "struct_client.h"
#include "stu.h"

static int kick_guard(struct cmd_args *args)
{
    if (args->strtab[args->i + 1] == NULL) {
        stu_dprintf(args->ctx->fds[args->client_id].fd,
                    "Usage: /kick <nickname>\n");
        return 1;
    }
    return 0;
}

int kick(struct cmd_args *args)
{
    char *client_to_kick;
    int last;
    int j;

    if (kick_guard(args) == 1)
        return 1;
    j = 1;
    last = args->ctx->connected_clients;
    client_to_kick = args->strtab[args->i + 1];
    client_to_kick[stu_strlen(client_to_kick) - 1] = '\0';
    while (j <= last) {
        if (stu_strcmp(args->client_data[j].nickname, client_to_kick) == 0) {
            stu_dprintf(args->ctx->fds[j].fd, "%s\n", "You were kick :(");
            close(args->ctx->fds[j].fd);
            args->ctx->fds[j] = args->ctx->fds[last];
            args->client_data[j] = args->client_data[last];
            args->ctx->fds[last].fd = -1;
            args->ctx->fds[last].events = 0;
            args->ctx->fds[last].revents = 0;
            args->ctx->connected_clients -= 1;
            return 0;
        }
        j += 1;
    }
    stu_dprintf(args->ctx->fds[args->client_id].fd, "%s does not exist\n",
                client_to_kick);
    return 1;
}
