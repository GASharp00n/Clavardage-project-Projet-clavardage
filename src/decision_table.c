/*
 * E89 Pedagogical & Technical Lab
 * project: decision_table.c
 * created on:  2026-06-03 - 08:32 +0200
 * 1st author:  emma.ploton/sacha.juillard
 * description: decision table for the commands
 */

#include <netinet/in.h>
#include <poll.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>
#include "struct_client.h"
#include "stu.h"
#include "header.h"

const struct com_table_row COM_TABLE[] = {
    {"/kick", kick},
    {"/wisp", wisp},
    {"/nick", nick},
    {"/logout\n", logout},
    {"/mute", mute},
    {"/juan\n", juan},
    {"/ouch\n", ouch},
    {"/horror\n", horror},
    {"/macron\n", macron},
    {"/gnomed\n", gnomed},
    {"/man\n", man},
    {"/rickroll\n", rickroll},
    {"/spungboy\n", spungboy},
};

const unsigned int COM_TABLE_LEN = sizeof(COM_TABLE) / sizeof(struct com_table_row);

static void free_strtab(char **strtab)
{
    int i;

    i = 0;
    while (strtab[i] != NULL) {
        free(strtab[i]);
        i += 1;
    }
    free(strtab);
}

static int find_and_exec(char **strtab, struct cmd_args *args)
{
    unsigned int idx;
    int i;

    i = 0;
    while (strtab[i] != NULL) {
        idx = 0;
        while (idx < COM_TABLE_LEN) {
            if (stu_strcmp(COM_TABLE[idx].cmd, strtab[i]) == 0) {
                args->i = i;
                return COM_TABLE[idx].fptr(args);
            }
            idx += 1;
        }
        i += 1;
    }
    stu_dprintf(args->ctx->fds[args->client_id].fd,
                "The commande: <%s> does not exist !\n", strtab[0]);
    return 0;
}

int decision_table(char *buffer, struct server_ctx *ctx, int client_id,
                   struct client_state *client_data)
{
    char **strtab;
    struct cmd_args args;
    int ret;

    args.ctx = ctx;
    args.client_id = client_id;
    args.client_data = client_data;
    strtab = split(buffer, ' ');
    args.strtab = strtab;
    ret = find_and_exec(strtab, &args);
    free_strtab(strtab);
    return ret;
}
