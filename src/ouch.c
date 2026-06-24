/*
 * E89 Pedagogical & Technical Lab
 * project: clavardage
 * created on:  2026-06-07 - 18:48 +0200
 * 1st author:  sacha.juillard
 * description: ouch command
 */

#include "header.h"
#include "struct_client.h"

int ouch(struct cmd_args *args)
{
    send_file("assets/ouch.txt", args);
    return (0);
}
