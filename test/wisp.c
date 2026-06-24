#include <criterion/criterion.h>
#include <poll.h>
#include <unistd.h>
#include "header.h"
#include "struct_client.h"
#include "header_for_tests.h"
#include "stu.h"

Test(wisp, correct)
{
    struct pollfd fds[3];
    struct client_state client_data[3];
    struct server_ctx ctx;
    struct cmd_args args;
    char *strtab[4];

    fds[1].fd = 1;
    fds[2].fd = 1;
    strtab[0] = "/wisp";
    strtab[1] = "Emma";
    strtab[2] = "message";
    strtab[3] = NULL;
    stu_strcpy(client_data[1].nickname, "Sacha");
    stu_strcpy(client_data[2].nickname, "Emma");
    args.strtab = strtab;
    setup_args(&args, &ctx, fds, client_data);
    cr_assert_eq(wisp(&args), 0);
}

Test(wisp, nickname_unknown)
{
    struct pollfd fds[3];
    struct client_state client_data[3];
    struct server_ctx ctx;
    struct cmd_args args;
    char *strtab[4];

    fds[1].fd = 1;
    fds[2].fd = 1;
    strtab[0] = "/wisp";
    strtab[1] = "Jean";
    strtab[2] = "message";
    strtab[3] = NULL;
    stu_strcpy(client_data[1].nickname, "Sacha");
    stu_strcpy(client_data[2].nickname, "Armand");
    args.strtab = strtab;
    setup_args(&args, &ctx, fds, client_data);
    cr_assert_eq(wisp(&args), 1);
}

Test(wisp, no_nickname)
{
    struct pollfd fds[3];
    struct client_state client_data[3];
    struct server_ctx ctx;
    struct cmd_args args;
    char *strtab[3];

    fds[1].fd = 1;
    fds[2].fd = 1;
    strtab[0] = "/wisp";
    strtab[1] = NULL;
    args.strtab = strtab;
    setup_args(&args, &ctx, fds, client_data);
    cr_assert_eq(wisp(&args), 1);
}

Test(wisp, no_message)
{
    struct pollfd fds[3];
    struct client_state client_data[3];
    struct server_ctx ctx;
    struct cmd_args args;
    char *strtab[3];

    fds[1].fd = 1;
    fds[2].fd = 1;
    strtab[0] = "/wisp";
    strtab[1] = "Emma";
    strtab[2] = NULL;
    args.strtab = strtab;
    setup_args(&args, &ctx, fds, client_data);
    cr_assert_eq(wisp(&args), 1);
}
