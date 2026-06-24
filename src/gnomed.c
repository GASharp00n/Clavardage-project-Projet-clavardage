/*
 * E89 Pedagogical & Technical Lab
 * project: clavardage
 * created on:  2026-06-07 - 18:50 +0200
 * 1st author:  sacha.juillard
 * description: gnomed command
 */

#include "header.h"
#include "struct_client.h"

int gnomed(struct cmd_args *args)
{
    send_file("assets/gnomed.txt", args);
    return (0);
}
