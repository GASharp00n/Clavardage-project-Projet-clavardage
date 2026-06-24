/*
 * E89 Pedagogical & Technical Lab
 * project: clavardarge
 * created on:  2026-06-01 - 13:56 +0200
 * 1st author:  armand.bassin
 * description: /nick cmd
 */

#include <poll.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include "stu.h"
#include "struct_client.h"
#include "header.h"

int unique_nickname(struct cmd_args *args, char *newnick, int fd)
{
    int i;

    i = 1;
    while (i <= args->ctx->connected_clients) {
        if (stu_strcmp(args->client_data[i].nickname, newnick) == 0) {
            stu_dprintf(fd, "The nickname %s is already use\n", newnick);
            return 1;
        }
        i += 1;
    }
    return 0;
}

int nick(struct cmd_args *args)
{
    char *newnick;
    int fd;
    int len;

    fd = args->ctx->fds[args->client_id].fd;
    newnick = args->strtab[args->i + 1];
    if (newnick == NULL) {
        stu_dprintf(fd, "Usage: /nick <pseudo>\n");
        return 1;
    }
    len = stu_strlen(newnick);
    if (newnick[len - 1] == '\n') {
        newnick[len - 1] = '\0';
    }
    if (stu_strlen(newnick) >= 30) {
        stu_dprintf(fd, "Your username must be less than 30 characters.\n");
        return 1;
    }
    if (unique_nickname(args, newnick, fd) == 0) {
        stu_strcpy(args->client_data[args->client_id].nickname, newnick);
        stu_dprintf(fd, "Your username is now: %s\n",
                    args->client_data[args->client_id].nickname);
    }
    return 0;
}
