/*
 * E89 Pedagogical & Technical Lab
 * project: clavardage
 * created on:  2026-06-07 - 18:49 +0200
 * 1st author:  sacha.juillard
 * description: macron command
 */

#include "header.h"
#include "struct_client.h"

int macron(struct cmd_args *args)
{
    send_file("assets/macron.txt", args);
    return (0);
}
