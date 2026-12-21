#include "parser.h"

int is_blank(char c)
{
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

const char *skip_blanks(const char *str)
{
    while (is_blank(*str)) {
        str++;
    }
    return str;
}

static double parse_integer(const char **cursor, int *digits)
{
    const char *s = *cursor;
    double value = 0.0;

    while (*s >= '0' && *s <= '9') {
        value = value * 10.0 + (*s - '0');
        (*digits)++;
        s++;
    }
    *cursor = s;
    return value;
}

static double parse_fraction(const char **cursor, int *digits)
{
    const char *s = *cursor;
    double value = 0.0;
    double scale = 1.0;

    while (*s >= '0' && *s <= '9') {
        if (scale < PARSER_MAX_PRECISION) {
            value = value * 10.0 + (*s - '0');
            scale *= 10.0;
        }
        (*digits)++;
        s++;
    }
    *cursor = s;
    return value / scale;
}

int parse_number(const char **cursor, float *out)
{
    const char *s = skip_blanks(*cursor);
    int negative = 0;
    int digits = 0;
    double value;

    if (*s == '-' || *s == '+') {
        negative = (*s == '-');
        s++;
    }
    value = parse_integer(&s, &digits);
    if (*s == '.') {
        s++;
        value += parse_fraction(&s, &digits);
    }
    if (digits == 0 || (*s != '\0' && !is_blank(*s))
        || value > PARSER_MAX_VALUE) {
        return -1;
    }
    *out = (float)(negative ? -value : value);
    *cursor = s;
    return 0;
}
