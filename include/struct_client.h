/* -
*  E89 Pedagogical & Technical Lab
*  project: clavardage
*  created on:  2026-06-03 - 08:58 +0200
*  1st author:  sacha.juillard
*  description: struct for the client
*/

#ifndef STRUCT_CLIENT_H
#define STRUCT_CLIENT_H

#include <poll.h>

struct client_state {
    char nickname[31];
    time_t muted;
};

struct server_ctx {
    struct pollfd *fds;
    int connected_clients;
    int max_clients;
};

struct cmd_args {
    char **strtab;
    int i;
    struct server_ctx *ctx;
    struct client_state *client_data;
    int client_id;
};

struct com_table_row {
    char *cmd;
    int (*fptr)(struct cmd_args *args);
};

typedef struct client_state s_client_state;
typedef struct server_ctx s_server_ctx;
typedef struct cmd_args s_cmd_args;
typedef struct com_table_row s_com_table_row;

#endif
