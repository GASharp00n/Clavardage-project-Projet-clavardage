/*
 * E89 Pedagogical & Technical Lab
 * project: clavardage
 * created on:  2026-05-26 - 16:31 +0200
 * 1st author:  emma.ploton
 * description: main
 */
#include <stdlib.h>
#include <stdio.h>
#include "header.h"
#include "stu.h"

int main(int argc, char **argv)
{
    int port;
    int max_clients;

    if (argc < 3) {
        stu_dprintf(1, "Usage: %s -p <port>\n", argv[0]);
        return 1;
    }
    port = get_opt(argc, argv, 'p');
    if (has_opt(argc, argv, 'l') == 0) {
        max_clients = 0;
    } else {
        max_clients = get_opt(argc, argv, 'l');
    }
    if (port == 0) {
        stu_dprintf(1, "Usage: %s -p <port>\n", argv[0]);
        return 1;
    }
    sock_server(port, max_clients, has_opt(argc, argv, 'f'));
    return 0;
}
