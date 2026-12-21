/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#include "utils.h"

int my_putstr(const char *str, int output_fd)
{
    if (str == NULL || output_fd < 0) {
        return -1;
    }
    write(output_fd, str, my_strlen(str));
    return 0;
}