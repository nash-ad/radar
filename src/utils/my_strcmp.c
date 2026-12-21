/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#include "utils.h"

int my_strcmp(const char *s1, const char *s2)
{
    int a = 0;
    int b = 0;

    if (s1 == NULL) {
        return (s2 == NULL) ? 0 : -s2[0];
    }
    if (s2 == NULL) {
        return s1[0];
    }
    while (s1[a] != '\0' && s2[b] != '\0') {
        if (s1[a] != s2[b]) {
            return s1[a] - s2[b];
        }
        a++;
        b++;
    }
    return s1[a] - s2[b];
}
