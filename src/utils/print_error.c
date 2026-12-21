/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#include "utils.h"

void print_error(const char *module, const char *reason)
{
    my_putstr("Error in ", 2);
    my_putstr(module, 2);
    my_putstr(": ", 2);
    my_putstr(reason, 2);
    my_putstr("\n", 2);
}
