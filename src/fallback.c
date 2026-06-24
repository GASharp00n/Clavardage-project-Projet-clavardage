/*
 * E89 Pedagogical & Technical Lab
 * project: Clavardage
 * created on:  2026-05-25 - 15:23 +0200
 * 1st author:  emma.ploton
 * description: fallback
 */
#include <errno.h>
#include <netinet/in.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int fallback(int port, struct sockaddr_in *server_addr, int server_sock)
{
    while (1) {
        server_addr->sin_port = htons(port);
        if (bind(server_sock,
                 (struct sockaddr *)server_addr, sizeof(*server_addr)) != -1) {
            return port;
        }
        port += 1;
    }
}
