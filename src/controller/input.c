/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#include "controller.h"

static void handle_key(controller_t *ctl)
{
    switch (ctl->evt.key.code) {
        case sfKeyL:
            ctl->ui.display_hitboxes = !(ctl->ui.display_hitboxes);
            break;
        case sfKeyS:
            ctl->ui.display_sprites = !(ctl->ui.display_sprites);
            break;
        default:
            break;
    }
}

void controller_handle_input_event(controller_t *ctl)
{
    while (sfRenderWindow_pollEvent(ctl->ui.window, &(ctl->evt))) {
        if (ctl->evt.type == sfEvtClosed) {
            sfRenderWindow_close(ctl->ui.window);
        }
        if (ctl->evt.type == sfEvtKeyPressed)
            handle_key(ctl);
    }
}
