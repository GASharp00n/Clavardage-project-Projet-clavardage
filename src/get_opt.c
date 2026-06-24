/*
 * E89 Pedagogical & Technical Lab
 * project: clavardage
 * created on:  2026-05-26 - 15:01 +0200
 * 1st author:  emma.ploton
 * description: options
 */
#include "stu.h"
#include <stddef.h>

int get_opt(int argc, char **argv, const char opt)
{
    const char *port;

    port = has_opt_value(argc, argv, opt);
    if (port != NULL) {
        return stu_atoi(port);
    } else {
        return 0;
    }
}
