/*
 * E89 Pedagogical & Technical Lab
 * project: clavardage
 * created on:  2026-06-01 - 14:39 +0200
 * 1st author:  emma.ploton
 * description: cmd mute
 */

#include <unistd.h>
#include <time.h>
#include <sys/stat.h>
#include <stdio.h>
#include <poll.h>
#include "stu.h"
#include "struct_client.h"

int mute(struct cmd_args *args)
{
    char *client_to_mute;
    char *muted_time_str;
    time_t muted_end;
    int j;

    if (args->strtab[args->i + 1] == NULL || args->strtab[args->i + 2] == NULL
        || stu_atoi(args->strtab[args->i + 2]) == 0) {
        stu_dprintf(args->ctx->fds[args->client_id].fd,
                    "Usage: /mute <nickname> <seconds>\n");
        return 1;
    }
    client_to_mute = args->strtab[args->i + 1];
    muted_time_str = args->strtab[args->i + 2];
    muted_end = time(NULL) + stu_atoi(muted_time_str);
    j = 1;
    while (j <= args->ctx->connected_clients) {
        if (stu_strcmp(args->client_data[j].nickname, client_to_mute) == 0) {
            stu_dprintf(args->ctx->fds[j].fd, "You're mute for %d seconds\n",
                        stu_atoi(muted_time_str));
            args->client_data[j].muted = muted_end;
            return 0;
        }
        j += 1;
    }
    stu_dprintf(args->ctx->fds[args->client_id].fd, "%s does not exist\n",
                 client_to_mute);
    return 1;
}

