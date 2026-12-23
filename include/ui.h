/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#ifndef UI_H
#define UI_H

#include <CSFML/Graphics.h>
#include "utils.h"

typedef struct ui_s {
    sfRenderWindow *window;
} ui_t;

int ui_load(ui_t *ui);
void ui_free(ui_t *ui);

#endif // UI_H