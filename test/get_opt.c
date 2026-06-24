/*
 * E89 Pedagogical & Technical Lab
 * project: chat
 * created on:  2026-05-28 - 14:18 +0200
 * 1st author:  armand.bassin
 * description: criterion test get_opt
 */

#include <criterion/criterion.h>
#include "header.h"

Test(get_opt, returns_value_for_existing_option)
{
    char *argv[] = {"./chat_server", "-p", "4242", "-l", "10"};
    int argc;
    int result;

    argc = 5;
    result = get_opt(argc, argv, 'p');
    cr_assert_eq(result, 4242,
        "get_opt should return 4242 for -p 4242");
}

Test(get_opt, returns_zero_when_option_missing)
{
    char *argv[] = {"./chat_server", "-p", "4242"};
    int argc;
    int result;

    argc = 3;
    result = get_opt(argc, argv, 'z');
    cr_assert_eq(result, 0,
        "get_opt should return 0 when option does not exist");
}
