/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#include "controller.h"

static void handle_key(controller_t *ctl)
{
    if (ctl->evt.key.code == sfKeyL)
        ctl->ui.display_hitboxes = !(ctl->ui.display_hitboxes);
    if (ctl->evt.key.code == sfKeyS)
        ctl->ui.display_sprites = !(ctl->ui.display_sprites);
    if (ctl->evt.key.code == sfKeyM) {
        if (sfMusic_getStatus(ctl->ui.music) == sfPlaying)
            sfMusic_pause(ctl->ui.music);
        else
            sfMusic_play(ctl->ui.music);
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
