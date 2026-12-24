/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#include "controller.h"

static void render_towers(controller_t *ctl)
{
    tower_t *t = NULL;

    for (size_t i = 0; i < ctl->ecs->tower_count; i++) {
        t = &(ctl->ecs->towers[i]);
        sfCircleShape_setRadius(ctl->ui.control_area, t->radius);
        sfCircleShape_setOrigin(ctl->ui.control_area,
            (sfVector2f){t->radius, t->radius});
        sfCircleShape_setPosition(ctl->ui.control_area,
            (sfVector2f){t->pos.x, t->pos.y});
        sfRenderWindow_drawCircleShape(ctl->ui.window, ctl->ui.control_area, NULL);
    }
}

void controller_render(controller_t *ctl)
{
    sfColor clear_color = sfColor_fromRGB(0, 0, 0);

    sfRenderWindow_clear(ctl->ui.window, clear_color);

    render_towers(ctl);
    
    sfRenderWindow_display(ctl->ui.window);
}
