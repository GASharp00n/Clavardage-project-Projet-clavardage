/*
 * E89 Pedagogical & Technical Lab
 * project: clavardage
 * created on:  2026-06-07 - 19:50 +0200
 * 1st author:  sacha.juillard
 * description: rickroll command
 */

#include "header.h"
#include "struct_client.h"

int rickroll(struct cmd_args *args)
{
    send_file("assets/rickroll.txt", args);
    return (0);
}
