/*
 * E89 Pedagogical & Technical Lab
 * project: clavardage
 * created on:  2026-06-07 - 19:59 +0200
 * 1st author:  sacha.juillard
 * description: spungboy command
 */

#include "header.h"
#include "struct_client.h"

int spungboy(struct cmd_args *args)
{
    send_file("assets/spungboy.txt", args);
    return (0);
}
