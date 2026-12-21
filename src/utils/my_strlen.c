/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#include "utils.h"

int my_strlen(const char *str)
{
    int length = 0;

    if (str == NULL) {
        return -1;
    }
    while (str[length] != '\0') {
        length++;
    }
    return length;
}