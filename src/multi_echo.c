/*
 * E89 Pedagogical & Technical Lab
 * project: clavardage
 * created on:  2026-06-03 - 08:43 +0200
 * 1st author:  armand.bassin
 * description: multi echo file reused
 */

#include <errno.h>
#include <netinet/in.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>
#include "stu.h"
#include "header.h"
#include "struct_client.h"

int handle_stop(struct pollfd *fds, int connected_clients, int *server_running)
{
    int j;

    *server_running = 0;
    j = 1;
    while (j <= connected_clients) {
        shutdown(fds[j].fd, SHUT_RDWR);
        close(fds[j].fd);
        j += 1;
    }
    return (-1);
}

int broadcast_message(int i, struct server_ctx *ctx,
                      struct client_state *client_data, char *buffer)
{
    int j;
    time_t actual_time;

    if (buffer[0] == '/') {
        decision_table(buffer, ctx, i, client_data);
        return 0;
    }
    actual_time = time(NULL);
    if (actual_time <= client_data[i].muted) {
        stu_dprintf(ctx->fds[i].fd,
                    "Remaining muted time %d seconds\n",
                    client_data[i].muted - actual_time);
        return 0;
    }
    j = 1;
    while (j <= ctx->connected_clients) {
        if (j != i) {
            stu_dprintf(ctx->fds[j].fd, "%s: %s",
                        client_data[i].nickname, buffer);
        }
        j += 1;
    }
    return 0;
}


int handle_client_data(struct server_ctx *ctx,
                       struct client_state *client_data,
                       int i, int *server_running)
{
    char *buffer;
    int size_read;
    int last;

    buffer = malloc(sizeof(char) * 100);
    size_read = read(ctx->fds[i].fd, buffer, 99);
    if (size_read > 0) {
        buffer[size_read] = '\0';
        if (stu_strcmp("/shutdown\n", buffer) == 0) {
            free(buffer);
            return handle_stop(ctx->fds, ctx->connected_clients,
                               server_running);
        }
        broadcast_message(i, ctx, client_data, buffer);
    } else {
        last = ctx->connected_clients;
        close(ctx->fds[i].fd);
        ctx->fds[i] = ctx->fds[last];
        client_data[i] = client_data[last];
        ctx->fds[last].fd = -1;
        ctx->fds[last].events = 0;
        ctx->fds[last].revents = 0;
        ctx->connected_clients -= 1;
        free(buffer);
        return (1);
    }
    free(buffer);
    return (0);
}

int process_clients(struct server_ctx *ctx, int *server_running,
                    struct client_state *client_data)
{
    int i;

    i = 1;
    while (i <= ctx->connected_clients) {
        if (ctx->fds[i].revents & POLLIN) {
            if (handle_client_data(ctx, client_data, i, server_running) != 0) {
                continue;
            }
        }
        i += 1;
    }
    return 0;
}

int accept_new_client(int server_sock, struct server_ctx *ctx,
                      struct client_state *client_data)
{
    int new_sock;

    new_sock = accept(server_sock, NULL, NULL);
    if (new_sock == -1) {
        stu_dprintf(2, "accept: %s\n", strerror(errno));
        return (-1);
    }
    if (ctx->max_clients != 0) {
        if (ctx->connected_clients >= ctx->max_clients) {
            write(new_sock, MSG_FULL, stu_strlen(MSG_FULL));
            close(new_sock);
            return (-1);
        }
    }
    ctx->connected_clients += 1;
    ctx->fds[ctx->connected_clients].fd = new_sock;
    ctx->fds[ctx->connected_clients].events = POLLIN;
    ctx->fds[ctx->connected_clients].revents = 0;
    stu_strcpy(client_data[ctx->connected_clients].nickname, "anonymous");
    client_data[ctx->connected_clients].muted = 0;
    return 0;
}

void server_running(struct server_ctx *ctx, int server_sock)
{
    int running;
    int count;
    struct client_state *client_data;

    client_data = malloc(sizeof(struct client_state) * 101);
    running = 1;
    ctx->connected_clients = 0;
    while (running == 1) {
        count = 0;
        while (count <= ctx->connected_clients) {
            ctx->fds[count].revents = 0;
            count += 1;
        }
        if (poll(ctx->fds, ctx->connected_clients + 1, 1000) == -1) {
            stu_dprintf(2, "poll %s\n", strerror(errno));
        }
        if (ctx->fds[0].revents & POLLIN) {
            accept_new_client(server_sock, ctx, client_data);
        }
        process_clients(ctx, &running, client_data);
    }
    free(client_data);
}

int init_server(int port, int if_fallback)
{
    int server_sock;
    struct sockaddr_in server_addr;
    int opt;

    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        stu_dprintf(2, "socket: %s\n", strerror(errno));
        return (-1);
    }
    opt = 1;
    setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if (if_fallback == 1) {
        port = fallback(port, &server_addr, server_sock);
    } else {
        server_addr.sin_port = htons(port);
        bind(server_sock,
             (struct sockaddr *) &server_addr, sizeof(server_addr));
    }
    if (listen(server_sock, 10) == -1) {
        stu_dprintf(2, "listen: %s\n", strerror(errno));
        return (-1);
    }
    stu_dprintf(1, "Server listening on port %d\n", port);
    return server_sock;
}

int sock_server(int port, int max_clients, int if_fallback)
{
    int server_sock;
    struct server_ctx ctx;

    server_sock = init_server(port, if_fallback);
    if (server_sock == -1) {
        return (1);
    }
    if (max_clients == 0) {
        ctx.fds = malloc(sizeof(struct pollfd) * 101);
    } else {
        ctx.fds = malloc(sizeof(struct pollfd) * (max_clients + 1));
    }
    ctx.max_clients = max_clients;
    ctx.fds[0].fd = server_sock;
    ctx.fds[0].events = POLLIN;
    server_running(&ctx, server_sock);
    free(ctx.fds);
    close(server_sock);
    return (0);
}
