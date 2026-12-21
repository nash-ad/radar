/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include "utils.h"

/* ---------- my_strlen ---------- */

Test(my_strlen, empty_string)
{
    cr_assert_eq(my_strlen(""), 0);
}

Test(my_strlen, single_char)
{
    cr_assert_eq(my_strlen("a"), 1);
}

Test(my_strlen, regular_string)
{
    cr_assert_eq(my_strlen("my_radar"), 8);
}

Test(my_strlen, with_spaces_and_special_chars)
{
    cr_assert_eq(my_strlen("hello world\n\t!"), 14);
}

Test(my_strlen, stops_at_first_nul)
{
    cr_assert_eq(my_strlen("abc\0def"), 3);
}

Test(my_strlen, long_string)
{
    char buf[4097];

    memset(buf, 'x', 4096);
    buf[4096] = '\0';
    cr_assert_eq(my_strlen(buf), 4096);
}

Test(my_strlen, null_returns_minus_one)
{
    cr_assert_eq(my_strlen(NULL), -1);
}

Test(my_strlen, matches_libc)
{
    const char *samples[] = {"", "a", "radar", "with space", "1234567890"};

    for (size_t i = 0; i < sizeof(samples) / sizeof(*samples); i++)
        cr_assert_eq(my_strlen(samples[i]), (int)strlen(samples[i]),
            "mismatch on \"%s\"", samples[i]);
}

/* ---------- my_strcmp ---------- */

Test(my_strcmp, equal_strings)
{
    cr_assert_eq(my_strcmp("radar", "radar"), 0);
}

Test(my_strcmp, both_empty)
{
    cr_assert_eq(my_strcmp("", ""), 0);
}

Test(my_strcmp, first_smaller)
{
    cr_assert_lt(my_strcmp("abc", "abd"), 0);
}

Test(my_strcmp, first_greater)
{
    cr_assert_gt(my_strcmp("abd", "abc"), 0);
}

Test(my_strcmp, returns_char_difference)
{
    cr_assert_eq(my_strcmp("b", "a"), 1);
    cr_assert_eq(my_strcmp("a", "c"), -2);
}

Test(my_strcmp, prefix_is_smaller)
{
    cr_assert_lt(my_strcmp("abc", "abcd"), 0);
    cr_assert_gt(my_strcmp("abcd", "abc"), 0);
}

Test(my_strcmp, empty_vs_non_empty)
{
    cr_assert_lt(my_strcmp("", "a"), 0);
    cr_assert_gt(my_strcmp("a", ""), 0);
}

Test(my_strcmp, is_case_sensitive)
{
    cr_assert_neq(my_strcmp("Radar", "radar"), 0);
    cr_assert_lt(my_strcmp("Radar", "radar"), 0);
}

Test(my_strcmp, differs_in_the_middle)
{
    cr_assert_lt(my_strcmp("abcxef", "abcyef"), 0);
}

Test(my_strcmp, same_pointer)
{
    const char *s = "same";

    cr_assert_eq(my_strcmp(s, s), 0);
}

Test(my_strcmp, sign_matches_libc)
{
    const char *samples[] = {"", "a", "ab", "abc", "b", "B", "radar"};
    size_t n = sizeof(samples) / sizeof(*samples);
    int mine;
    int ref;

    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < n; j++) {
            mine = my_strcmp(samples[i], samples[j]);
            ref = strcmp(samples[i], samples[j]);
            cr_assert_eq((mine > 0) - (mine < 0), (ref > 0) - (ref < 0),
                "sign mismatch on (\"%s\", \"%s\")", samples[i], samples[j]);
        }
    }
}

Test(my_strcmp, both_null_are_equal)
{
    cr_assert_eq(my_strcmp(NULL, NULL), 0);
}

Test(my_strcmp, null_vs_empty_string)
{
    cr_assert_eq(my_strcmp(NULL, ""), 0);
    cr_assert_eq(my_strcmp("", NULL), 0);
}

Test(my_strcmp, null_vs_non_empty_is_non_zero)
{
    cr_assert_neq(my_strcmp(NULL, "a"), 0);
    cr_assert_neq(my_strcmp("a", NULL), 0);
}

/*
 * my_strcmp(NULL, "a") returns +'a' (like my_strcmp("a", NULL)), so the
 * comparison is not antisymmetric. Enable once my_strcmp returns -s2[0]
 * when s1 is NULL.
 */
Test(my_strcmp, null_is_smaller_than_non_empty)
{
    cr_assert_lt(my_strcmp(NULL, "a"), 0);
    cr_assert_gt(my_strcmp("a", NULL), 0);
}

/* ---------- my_putstr ---------- */

static void read_pipe(int fd, char *buf, size_t size)
{
    ssize_t n = read(fd, buf, size - 1);

    buf[n < 0 ? 0 : n] = '\0';
}

Test(my_putstr, writes_string_to_fd)
{
    int fds[2];
    char buf[64];

    cr_assert_eq(pipe(fds), 0);
    cr_assert_eq(my_putstr("hello", fds[1]), 0);
    close(fds[1]);
    read_pipe(fds[0], buf, sizeof(buf));
    close(fds[0]);
    cr_assert_str_eq(buf, "hello");
}

Test(my_putstr, does_not_append_newline)
{
    int fds[2];
    char buf[64];

    cr_assert_eq(pipe(fds), 0);
    my_putstr("abc", fds[1]);
    close(fds[1]);
    read_pipe(fds[0], buf, sizeof(buf));
    close(fds[0]);
    cr_assert_eq(strlen(buf), 3);
}

Test(my_putstr, empty_string_writes_nothing)
{
    int fds[2];
    char buf[8];

    cr_assert_eq(pipe(fds), 0);
    cr_assert_eq(my_putstr("", fds[1]), 0);
    close(fds[1]);
    read_pipe(fds[0], buf, sizeof(buf));
    close(fds[0]);
    cr_assert_str_empty(buf);
}

Test(my_putstr, successive_calls_are_concatenated)
{
    int fds[2];
    char buf[64];

    cr_assert_eq(pipe(fds), 0);
    my_putstr("foo", fds[1]);
    my_putstr("bar", fds[1]);
    close(fds[1]);
    read_pipe(fds[0], buf, sizeof(buf));
    close(fds[0]);
    cr_assert_str_eq(buf, "foobar");
}

Test(my_putstr, writes_to_stdout, .init = cr_redirect_stdout)
{
    char buf[32] = {0};
    FILE *out;

    cr_assert_eq(my_putstr("to stdout", STDOUT_FILENO), 0);
    fflush(stdout);
    out = cr_get_redirected_stdout();
    cr_assert_not_null(out);
    cr_assert_not_null(fgets(buf, sizeof(buf), out));
    cr_assert_str_eq(buf, "to stdout");
}

Test(my_putstr, writes_to_stderr, .init = cr_redirect_stderr)
{
    char buf[32] = {0};
    FILE *err;

    cr_assert_eq(my_putstr("to stderr", STDERR_FILENO), 0);
    fflush(stderr);
    err = cr_get_redirected_stderr();
    cr_assert_not_null(err);
    cr_assert_not_null(fgets(buf, sizeof(buf), err));
    cr_assert_str_eq(buf, "to stderr");
}

Test(my_putstr, null_string_returns_minus_one)
{
    cr_assert_eq(my_putstr(NULL, STDOUT_FILENO), -1);
}

Test(my_putstr, negative_fd_returns_minus_one)
{
    cr_assert_eq(my_putstr("hello", -1), -1);
}

Test(my_putstr, null_string_writes_nothing)
{
    int fds[2];
    char buf[8];

    cr_assert_eq(pipe(fds), 0);
    my_putstr(NULL, fds[1]);
    close(fds[1]);
    read_pipe(fds[0], buf, sizeof(buf));
    close(fds[0]);
    cr_assert_str_empty(buf);
}
