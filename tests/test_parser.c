/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "parser.h"

#define EPS 1e-4f

/* ---------- helpers ---------- */

/* Writes content to a temporary file and loads it as a script. */
static int load_content(const char *content, script_t *script)
{
    char path[] = "/tmp/radar_test_XXXXXX";
    int fd = mkstemp(path);
    int ret;

    cr_assert_neq(fd, -1);
    cr_assert_eq(write(fd, content, strlen(content)), (ssize_t)strlen(content));
    close(fd);
    ret = script_load(path, script);
    unlink(path);
    return ret;
}

static void assert_stderr_contains(const char *needle)
{
    char buf[512] = {0};
    FILE *err = cr_get_redirected_stderr();

    fflush(stderr);
    cr_assert_not_null(err);
    fread(buf, 1, sizeof(buf) - 1, err);
    cr_assert_not_null(strstr(buf, needle), "stderr was: \"%s\"", buf);
}

/* ---------- parse_number ---------- */

static int num(const char *str, float *out)
{
    const char *cursor = str;

    return parse_number(&cursor, out);
}

Test(parse_number, integer)
{
    float v = 0;

    cr_assert_eq(num("42", &v), 0);
    cr_assert_float_eq(v, 42.0f, EPS);
}

Test(parse_number, zero)
{
    float v = 1;

    cr_assert_eq(num("0", &v), 0);
    cr_assert_float_eq(v, 0.0f, EPS);
}

Test(parse_number, negative_and_explicit_plus)
{
    float v = 0;

    cr_assert_eq(num("-17", &v), 0);
    cr_assert_float_eq(v, -17.0f, EPS);
    cr_assert_eq(num("+8", &v), 0);
    cr_assert_float_eq(v, 8.0f, EPS);
}

Test(parse_number, decimals)
{
    float v = 0;

    cr_assert_eq(num("3.25", &v), 0);
    cr_assert_float_eq(v, 3.25f, EPS);
    cr_assert_eq(num("-0.5", &v), 0);
    cr_assert_float_eq(v, -0.5f, EPS);
}

Test(parse_number, leading_and_trailing_dot)
{
    float v = 0;

    cr_assert_eq(num(".5", &v), 0);
    cr_assert_float_eq(v, 0.5f, EPS);
    cr_assert_eq(num("5.", &v), 0);
    cr_assert_float_eq(v, 5.0f, EPS);
}

Test(parse_number, long_fraction_like_python_floats)
{
    float v = 0;

    cr_assert_eq(num("0.30000000000000004", &v), 0);
    cr_assert_float_eq(v, 0.3f, EPS);
}

Test(parse_number, stops_at_blank_and_advances_cursor)
{
    const char *cursor = "12 34";
    float v = 0;

    cr_assert_eq(parse_number(&cursor, &v), 0);
    cr_assert_float_eq(v, 12.0f, EPS);
    cr_assert_str_eq(cursor, " 34");
    cr_assert_eq(parse_number(&cursor, &v), 0);
    cr_assert_float_eq(v, 34.0f, EPS);
}

Test(parse_number, rejects_garbage)
{
    float v = 0;
    const char *bad[] = {"", " ", "abc", "12abc", "1.2.3", "--1", "+", "-",
        ".", "1e5", "nan", "inf", "0x10", "1,5"};

    for (size_t i = 0; i < sizeof(bad) / sizeof(*bad); i++)
        cr_assert_eq(num(bad[i], &v), -1, "\"%s\" should be rejected", bad[i]);
}

Test(parse_number, rejects_overflow)
{
    float v = 0;

    cr_assert_eq(num("99999999999999999999999", &v), -1);
    cr_assert_eq(num("1e400", &v), -1);
}

Test(parse_number, failure_leaves_cursor_untouched)
{
    const char *str = "12abc";
    const char *cursor = str;
    float v = 0;

    cr_assert_eq(parse_number(&cursor, &v), -1);
    cr_assert_eq(cursor, str);
}

/* ---------- script_load: valid scripts ---------- */

Test(script_load, example_from_subject)
{
    script_t s;

    cr_assert_eq(load_content("A 815 321 1484 166 5 0\n"
        "A 1589 836 811 936 2 0\n"
        "A 202 894 103 34 3 0\n"
        "T 93 47 19\n"
        "T 49 56 25\n", &s), 0);
    cr_assert_eq(s.aircraft_count, 3);
    cr_assert_eq(s.tower_count, 2);
    cr_assert_float_eq(s.aircrafts[0].start.x, 815, EPS);
    cr_assert_float_eq(s.aircrafts[0].start.y, 321, EPS);
    cr_assert_float_eq(s.aircrafts[0].end.x, 1484, EPS);
    cr_assert_float_eq(s.aircrafts[0].end.y, 166, EPS);
    cr_assert_float_eq(s.aircrafts[0].speed, 5, EPS);
    cr_assert_float_eq(s.aircrafts[0].delay, 0, EPS);
    cr_assert_float_eq(s.aircrafts[2].speed, 3, EPS);
    cr_assert_float_eq(s.towers[0].pos.x, 93, EPS);
    cr_assert_float_eq(s.towers[0].pos.y, 47, EPS);
    cr_assert_float_eq(s.towers[0].radius, 19, EPS);
    cr_assert_float_eq(s.towers[1].radius, 25, EPS);
    script_free(&s);
}

Test(script_load, no_trailing_newline)
{
    script_t s;

    cr_assert_eq(load_content("A 1 2 3 4 5 6\nT 7 8 9", &s), 0);
    cr_assert_eq(s.aircraft_count, 1);
    cr_assert_eq(s.tower_count, 1);
    script_free(&s);
}

Test(script_load, only_towers)
{
    script_t s;

    cr_assert_eq(load_content("T 1 2 3\n", &s), 0);
    cr_assert_eq(s.aircraft_count, 0);
    cr_assert_eq(s.tower_count, 1);
    script_free(&s);
}

Test(script_load, only_aircrafts)
{
    script_t s;

    cr_assert_eq(load_content("A 1 2 3 4 5 6\n", &s), 0);
    cr_assert_eq(s.aircraft_count, 1);
    cr_assert_eq(s.tower_count, 0);
    script_free(&s);
}

Test(script_load, tabs_and_repeated_spaces)
{
    script_t s;

    cr_assert_eq(load_content("A\t1\t2   3 \t 4\t5\t6\n"
        "  T \t 7  8\t9  \n", &s), 0);
    cr_assert_float_eq(s.aircrafts[0].end.y, 4, EPS);
    cr_assert_float_eq(s.towers[0].radius, 9, EPS);
    script_free(&s);
}

Test(script_load, crlf_line_endings)
{
    script_t s;

    cr_assert_eq(load_content("A 1 2 3 4 5 6\r\nT 7 8 9\r\n", &s), 0);
    cr_assert_eq(s.aircraft_count, 1);
    cr_assert_eq(s.tower_count, 1);
    script_free(&s);
}

Test(script_load, blank_lines_are_skipped)
{
    script_t s;

    cr_assert_eq(load_content("\n\nA 1 2 3 4 5 6\n   \n\t\nT 7 8 9\n\n", &s), 0);
    cr_assert_eq(s.aircraft_count, 1);
    cr_assert_eq(s.tower_count, 1);
    script_free(&s);
}

Test(script_load, comment_lines_are_ignored)
{
    script_t s;

    cr_assert_eq(load_content("# my script\nA 1 2 3 4 5 6\n"
        "   # indented comment\n# T 1 1 1\nT 7 8 9\n", &s), 0);
    cr_assert_eq(s.aircraft_count, 1);
    cr_assert_eq(s.tower_count, 1);
    script_free(&s);
}

Test(script_load, floating_values)
{
    script_t s;

    cr_assert_eq(load_content("A 10.5 20.25 30 40 12.7 0.30000000000000004\n"
        "T 1.5 2.5 3.5\n", &s), 0);
    cr_assert_float_eq(s.aircrafts[0].start.x, 10.5f, EPS);
    cr_assert_float_eq(s.aircrafts[0].start.y, 20.25f, EPS);
    cr_assert_float_eq(s.aircrafts[0].speed, 12.7f, EPS);
    cr_assert_float_eq(s.aircrafts[0].delay, 0.3f, EPS);
    cr_assert_float_eq(s.towers[0].pos.x, 1.5f, EPS);
    cr_assert_float_eq(s.towers[0].radius, 3.5f, EPS);
    script_free(&s);
}

Test(script_load, negative_and_out_of_window_coordinates)
{
    script_t s;

    cr_assert_eq(load_content("A -5 0 1920 1080 3 0\nT -10 2000 5\n", &s), 0);
    cr_assert_float_eq(s.aircrafts[0].start.x, -5, EPS);
    cr_assert_float_eq(s.aircrafts[0].end.x, 1920, EPS);
    cr_assert_float_eq(s.aircrafts[0].end.y, 1080, EPS);
    cr_assert_float_eq(s.towers[0].pos.y, 2000, EPS);
    script_free(&s);
}

Test(script_load, preserves_order_of_entities)
{
    script_t s;

    cr_assert_eq(load_content("T 1 1 1\nA 1 1 1 1 1 1\nT 2 2 2\n"
        "A 2 2 2 2 2 2\nT 3 3 3\n", &s), 0);
    cr_assert_eq(s.tower_count, 3);
    cr_assert_eq(s.aircraft_count, 2);
    cr_assert_float_eq(s.towers[0].radius, 1, EPS);
    cr_assert_float_eq(s.towers[1].radius, 2, EPS);
    cr_assert_float_eq(s.towers[2].radius, 3, EPS);
    cr_assert_float_eq(s.aircrafts[0].delay, 1, EPS);
    cr_assert_float_eq(s.aircrafts[1].delay, 2, EPS);
    script_free(&s);
}

Test(script_load, grows_past_initial_capacity)
{
    script_t s;
    char *content = malloc(100 * 40);
    size_t len = 0;

    cr_assert_not_null(content);
    for (int i = 0; i < 100; i++) {
        len += (size_t)sprintf(content + len, "A %d 0 0 0 1 0\n", i);
        len += (size_t)sprintf(content + len, "T %d 0 %d\n", i, i + 1);
    }
    cr_assert_eq(load_content(content, &s), 0);
    free(content);
    cr_assert_eq(s.aircraft_count, 100);
    cr_assert_eq(s.tower_count, 100);
    cr_assert_gt(s.aircraft_cap, SCRIPT_INITIAL_CAPACITY);
    for (int i = 0; i < 100; i++) {
        cr_assert_float_eq(s.aircrafts[i].start.x, (float)i, EPS);
        cr_assert_float_eq(s.towers[i].radius, (float)(i + 1), EPS);
    }
    script_free(&s);
}

/* ---------- script_load: rejected scripts ---------- */

static void assert_rejected(const char *content)
{
    script_t s;

    cr_assert_eq(load_content(content, &s), -1, "should reject: %s", content);
    cr_assert_null(s.aircrafts);
    cr_assert_null(s.towers);
    cr_assert_eq(s.aircraft_count, 0);
    cr_assert_eq(s.tower_count, 0);
}

Test(script_load, rejects_empty_file, .init = cr_redirect_stderr)
{
    assert_rejected("");
    assert_stderr_contains("no entity");
}

Test(script_load, rejects_blank_and_comment_only_file)
{
    cr_redirect_stderr();
    assert_rejected("\n   \n# nothing here\n\t\n");
}

Test(script_load, rejects_unknown_entity, .init = cr_redirect_stderr)
{
    assert_rejected("A 1 2 3 4 5 6\nX 1 2 3\n");
    assert_stderr_contains(":2: unknown entity type");
}

Test(script_load, rejects_lowercase_entity, .init = cr_redirect_stderr)
{
    assert_rejected("a 1 2 3 4 5 6\n");
}

Test(script_load, rejects_glued_entity_letter, .init = cr_redirect_stderr)
{
    assert_rejected("A1 2 3 4 5 6\n");
    assert_rejected("T1 2 3\n");
}

Test(script_load, rejects_missing_fields, .init = cr_redirect_stderr)
{
    assert_rejected("A 1 2 3 4 5\n");
    assert_stderr_contains("missing field");
    assert_rejected("T 1 2\n");
    assert_rejected("A\n");
    assert_rejected("T\n");
}

Test(script_load, rejects_extra_fields, .init = cr_redirect_stderr)
{
    assert_rejected("A 1 2 3 4 5 6 7\n");
    assert_stderr_contains("too many fields");
    assert_rejected("T 1 2 3 4\n");
}

Test(script_load, rejects_non_numeric_fields, .init = cr_redirect_stderr)
{
    assert_rejected("A 1 2 three 4 5 6\n");
    assert_stderr_contains("invalid number");
    assert_rejected("T 1 2 3x\n");
    assert_rejected("T 1 2 1e3\n");
}

Test(script_load, rejects_non_positive_speed, .init = cr_redirect_stderr)
{
    assert_rejected("A 1 2 3 4 0 0\n");
    assert_stderr_contains("speed");
    assert_rejected("A 1 2 3 4 -5 0\n");
}

Test(script_load, rejects_negative_delay, .init = cr_redirect_stderr)
{
    assert_rejected("A 1 2 3 4 5 -1\n");
    assert_stderr_contains("delay");
}

Test(script_load, rejects_non_positive_radius, .init = cr_redirect_stderr)
{
    assert_rejected("T 1 2 0\n");
    assert_stderr_contains("radius");
    assert_rejected("T 1 2 -3\n");
}

Test(script_load, one_bad_line_rejects_whole_script, .init = cr_redirect_stderr)
{
    assert_rejected("A 1 2 3 4 5 6\nT 1 2 3\nT oops\nA 1 2 3 4 5 6\n");
    assert_stderr_contains(":3:");
}

Test(script_load, error_message_names_the_file, .init = cr_redirect_stderr)
{
    script_t s;

    cr_assert_eq(script_load("/nonexistent/file.rdr", &s), -1);
    assert_stderr_contains("my_radar: /nonexistent/file.rdr:");
}

Test(script_load, rejects_missing_file, .init = cr_redirect_stderr)
{
    script_t s;

    cr_assert_eq(script_load("/nonexistent/file.rdr", &s), -1);
    cr_assert_null(s.aircrafts);
    cr_assert_null(s.towers);
}

Test(script_load, rejects_directory, .init = cr_redirect_stderr)
{
    script_t s;

    cr_assert_eq(script_load("/tmp", &s), -1);
    assert_stderr_contains("not a regular file");
}

Test(script_load, rejects_null_arguments)
{
    script_t s;

    cr_assert_eq(script_load(NULL, &s), -1);
    cr_assert_eq(script_load("/tmp/x", NULL), -1);
}

/* ---------- script_free ---------- */

Test(script_free, resets_the_script)
{
    script_t s;

    cr_assert_eq(load_content("A 1 2 3 4 5 6\nT 7 8 9\n", &s), 0);
    script_free(&s);
    cr_assert_null(s.aircrafts);
    cr_assert_null(s.towers);
    cr_assert_eq(s.aircraft_count, 0);
    cr_assert_eq(s.tower_count, 0);
}

Test(script_free, is_idempotent_and_null_safe)
{
    script_t s;

    cr_assert_eq(load_content("T 1 2 3\n", &s), 0);
    script_free(&s);
    script_free(&s);
    script_free(NULL);
}
