/*
 * E89 Pedagogical & Technical Lab
 * project: clavardage
 * created on:  2026-06-03 - 08:56 +0200
 * 1st author:  sacha.juillard/armand.bassin/emma.platon
 * description: header for overall functions
 */
#ifndef HEADER_H_
#define HEADER_H_

#include <netinet/in.h>
#include <poll.h>
#include "struct_client.h"

int fallback(int port, struct sockaddr_in *server_addr, int server_sock);
int get_opt(int argc, char **argv, const char opt);
int sock_server(int port, int max_clients, int if_fallback);
void server_running(struct server_ctx *ctx, int server_sock);
int nick(struct cmd_args *args);
int kick(struct cmd_args *args);
int wisp(struct cmd_args *args);
int mute(struct cmd_args *args);
int decision_table(char *buffer, struct server_ctx *ctx, int client_id,
        struct client_state *client_data);
int logout(struct cmd_args *args);
void send_file(const char *path, struct cmd_args *args);
int juan(struct cmd_args *args);
int ouch(struct cmd_args *args);
int horror(struct cmd_args *args);
int macron(struct cmd_args *args);
int gnomed(struct cmd_args *args);
int man(struct cmd_args *args);
int rickroll(struct cmd_args *args);
int spungboy(struct cmd_args *args);

#define MSG_FULL "The server is full sorry :("

#endif
