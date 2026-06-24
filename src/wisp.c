/*
 * E89 Pedagogical & Technical Lab
 * project: clavardage
 * created on:  2026-06-01 - 13:38 +0200
 * 1st author:  emma.ploton
 * description: cmd wisp
 */

#include <poll.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include "stu.h"
#include "header.h"
#include "struct_client.h"

int wisp(struct cmd_args *args)
{
    char *contact;
    char *message;
    int j;

    j = 1;
    contact = args->strtab[args->i + 1];
    message = args->strtab[args->i + 2];
    if (!contact || !message) {
        stu_dprintf(args->ctx->fds[args->client_id].fd,
                    "Usage: /wisp <pseudo> <message>\n");
        return 1;
    }
    while (j <= args->ctx->connected_clients) {
        if (stu_strcmp(args->client_data[j].nickname, contact) == 0) {
            stu_dprintf(args->ctx->fds[j].fd, "Whisper from %s: %s",
                        args->client_data[args->client_id].nickname, message);
            return 0;
        }
        j += 1;
    }
    stu_dprintf(args->ctx->fds[args->client_id].fd,
                "%s does not exist\n", contact);
    return 1;
}
