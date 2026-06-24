#include <criterion/criterion.h>
#include <poll.h>
#include <unistd.h>
#include "header.h"
#include "struct_client.h"
#include "header_for_tests.h"
#include "stu.h"

Test(kick, correct)
{
    struct pollfd fds[3];
    struct client_state client_data[3];
    struct server_ctx ctx;
    struct cmd_args args;
    char *strtab[3];
    char nickname[30];

    fds[1].fd = 1;
    fds[2].fd = 1;
    stu_strcpy(nickname, "armand\n");
    strtab[0] = "/kick";
    strtab[1] = nickname;
    strtab[2] = NULL;
    stu_strcpy(client_data[1].nickname, "emma");
    stu_strcpy(client_data[2].nickname, "armand");
    args.strtab = strtab;
    setup_args(&args, &ctx, fds, client_data);
    cr_assert_eq(kick(&args), 0);
}

Test(kick, nickname_unknow)
{
    struct pollfd fds[3];
    struct client_state client_data[3];
    struct server_ctx ctx;
    struct cmd_args args;
    char *strtab[3];
    char nickname[30];

    fds[1].fd = 1;
    fds[2].fd = 1;
    stu_strcpy(nickname, "Jean\n");
    strtab[0] = "/kick";
    strtab[1] = nickname;
    strtab[2] = NULL;
    stu_strcpy(client_data[1].nickname, "emma");
    stu_strcpy(client_data[2].nickname, "sacha");
    args.strtab = strtab;
    setup_args(&args, &ctx, fds, client_data);
    cr_assert_eq(kick(&args), 1);
}

Test(kick, no_nickname)
{
    struct pollfd fds[3];
    struct client_state client_data[3];
    struct server_ctx ctx;
    struct cmd_args args;
    char *strtab[2];

    fds[1].fd = 1;
    fds[2].fd = 1;
    strtab[0] = "/kick";
    strtab[1] = NULL;
    stu_strcpy(client_data[1].nickname, "sacha");
    stu_strcpy(client_data[2].nickname, "armand");
    args.strtab = strtab;
    setup_args(&args, &ctx, fds, client_data);
    cr_assert_eq(kick(&args), 1);
}

Test(kick, self_kick)
{
    struct pollfd fds[3];
    struct client_state client_data[3];
    struct server_ctx ctx;
    struct cmd_args args;
    char *strtab[3];
    char pseudo[] = "emma\n";

    fds[1].fd = 1;
    fds[2].fd = 1;
    strtab[0] = "/kick";
    strtab[1] = pseudo;
    strtab[2] = NULL;
    stu_strcpy(client_data[1].nickname, "emma");
    stu_strcpy(client_data[2].nickname, "armand");
    args.strtab = strtab;
    setup_args(&args, &ctx, fds, client_data);
    cr_assert_eq(kick(&args), 0);
}
