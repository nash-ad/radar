/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#include "controller.h"

void controller_render(controller_t *ctl)
{
    sfColor clear_color = sfColor_fromRGB(0, 0, 0);

    sfRenderWindow_clear(ctl->ui.window, clear_color);
    sfRenderWindow_display(ctl->ui.window);
}