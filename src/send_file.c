/*
 * E89 Pedagogical & Technical Lab
 * project: clavardage
 * created on:  2026-06-07 - 18:43 +0200
 * 1st author:  sacha.juillard
 * description: sends file content to all clients
 */

#include <fcntl.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include "header.h"
#include "struct_client.h"
#include "stu.h"

static char *read_file(const char *path)
{
    int fd;
    char *buffer;
    struct stat st;

    if (lstat(path, &st) != 0) {
        return (NULL);
    }
    fd = open(path, O_RDONLY);
    if (fd < 0) {
        return (NULL);
    }
    buffer = malloc(st.st_size + 1);
    if (!buffer) {
        close(fd);
        return (NULL);
    }
    if (read(fd, buffer, st.st_size) != st.st_size) {
        free(buffer);
        close(fd);
        return (NULL);
    }
    buffer[st.st_size] = '\0';
    close(fd);
    return (buffer);
}

void send_file(const char *path, struct cmd_args *args)
{
    char *buffer;
    int j;

    buffer = read_file(path);
    if (buffer == NULL) {
        stu_dprintf(args->ctx->fds[args->client_id].fd,
                    "Could not load file: %s\n", path);
        return;
    }
    j = 1;
    while (j <= args->ctx->connected_clients) {
        stu_dprintf(args->ctx->fds[j].fd, "%s", buffer);
        j += 1;
    }
    free(buffer);
}
