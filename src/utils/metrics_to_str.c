/*
** EPITECH PROJECT, 2026
** radar
** File description:
** metrics formatting
*/

#include "controller.h"

static char *append_str(char *dst, const char *src)
{
    while (*src != '\0')
        *dst++ = *src++;
    return dst;
}

static char *append_uint(char *dst, uint32_t value)
{
    uint32_t divisor = 1;

    while (value / divisor >= 10)
        divisor *= 10;
    while (divisor > 0) {
        *dst++ = '0' + (value / divisor) % 10;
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

/* `str` must be able to hold METRICS_STR_SIZE characters. */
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
