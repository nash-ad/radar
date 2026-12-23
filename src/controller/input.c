/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#include "controller.h"

void controller_handle_input_event(controller_t *ctl)
{
    while (sfRenderWindow_pollEvent(ctl->ui.window, &(ctl->evt))) {
        if (ctl->evt.type == sfEvtClosed) {
            sfRenderWindow_close(ctl->ui.window);
        }
    }
}