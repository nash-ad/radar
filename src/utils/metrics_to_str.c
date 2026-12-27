/*
** EPITECH PROJECT, 2026
** radar
** File description:
** metrics formatting
*/

#include "controller.h"

static char *append_str(char *dst, const char *src)
{
    while (*src != '\0') {
        *dst = *src;
        dst++;
        src++;
    }
    return dst;
}

static char *append_uint(char *dst, uint32_t value)
{
    uint32_t divisor = 1;

    while (value / divisor >= 10)
        divisor *= 10;
    while (divisor > 0) {
        *dst = '0' + (value / divisor) % 10;
        dst++;
        divisor /= 10;
    }
    return dst;
}

static char *append_line(char *dst, const char *label, uint32_t value)
{
    dst = append_str(dst, label);
    dst = append_uint(dst, value);
    return append_str(dst, "\n");
}

void metrics_to_str(const metrics_t *metrics, char *str)
{
    str = append_line(str, "FPS: ", metrics->fps);
    str = append_line(str, "WAITING: ", metrics->planes_waiting);
    str = append_line(str, "FLYING: ", metrics->planes_flying);
    str = append_line(str, "LANDED: ", metrics->planes_landed);
    str = append_line(str, "CRASHED: ", metrics->planes_crashed);
    str = append_line(str, "TOTAL: ", metrics->total_planes);
    *str = '\0';
}

void time_to_str(float seconds, char *str)
{
    uint32_t tenths = 0;

    if (seconds >= TIME_MAX_SECONDS)
        seconds = TIME_MAX_SECONDS;
    if (seconds > 0.0f)
        tenths = (uint32_t)(seconds * 10.0f);
    str = append_str(str, "Time: ");
    str = append_uint(str, tenths / 10);
    *str = '.';
    str++;
    str = append_uint(str, tenths % 10);
    *str = 's';
    str++;
    *str = '\0';
}
