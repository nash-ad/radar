/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#ifndef UI_H
#define UI_H

#include <SFML/Graphics.h>


typedef struct ui_s {
    sfRenderWindow *window;
    sfFont *font;
    sfText *text;
} ui_t;

#endif // UI_H