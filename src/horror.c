/*
 * E89 Pedagogical & Technical Lab
 * project: clavardage
 * created on:  2026-06-07 - 18:49 +0200
 * 1st author:  sacha.juillard
 * description: horror command
 */

#include "header.h"
#include "struct_client.h"

int horror(struct cmd_args *args)
{
    send_file("assets/horror.txt", args);
    return (0);
}
