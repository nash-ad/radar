/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#include "controller.h"

static sfVector2f vec2_to_vector2f(vec2_t v)
{
    return (sfVector2f){v.x, v.y};
}

static void render_towers(controller_t *ctl)
{
    tower_t *t = NULL;

    for (size_t i = 0; i < ctl->ecs->tower_count; i++) {
        t = &(ctl->ecs->towers[i]);
        sfCircleShape_setRadius(ctl->ui.control_area, t->radius);
        sfCircleShape_setOrigin(ctl->ui.control_area,
            (sfVector2f){t->radius, t->radius});
        sfCircleShape_setPosition(ctl->ui.control_area,
            vec2_to_vector2f(t->pos));
        sfSprite_setPosition(ctl->ui.tower_sprite, vec2_to_vector2f(t->pos));
        sfRenderWindow_drawSprite(ctl->ui.window, ctl->ui.tower_sprite, NULL);
        sfRenderWindow_drawCircleShape(ctl->ui.window, ctl->ui.control_area, NULL);
    }
}

static void render_planes(controller_t *ctl)
{
    sfRenderStates states = sfRenderStates_default;
    vec2_t corners[4] = {vec2_create(10, 10), vec2_create(-10, 10),
        vec2_create(-10, -10), vec2_create(10, -10)};
    vec2_t texcoords[4] = {vec2_create(0, 0), vec2_create(20, 0),
        vec2_create(20, 20), vec2_create(0, 20)};
    int order[6] = {0, 1, 2, 0, 2, 3};
    plane_t *p = NULL;
    sfVertex *v = NULL;

    states.texture = ctl->ui.plane_tex;
    for (size_t i = 0; i < ctl->ecs->plane_count; i++) {
        p = &(ctl->ecs->planes[(int)i]);
        for (int k = 0; k < 6; k++) {
            v = sfVertexArray_getVertex(ctl->ui.plane_vts, i * 6 + (size_t)k);
            v->position = vec2_to_vector2f(vec2_add(corners[order[k]], p->pos));
            v->texCoords = vec2_to_vector2f(texcoords[order[k]]);
            v->color = sfColor_fromRGB(255, 255, 255);
        }
    }
    sfRenderWindow_drawVertexArray(ctl->ui.window, ctl->ui.plane_vts, &states);
}

void controller_render(controller_t *ctl)
{
    sfColor clear_color = sfColor_fromRGB(0, 0, 0);

    sfRenderWindow_clear(ctl->ui.window, clear_color);
    render_towers(ctl);
    render_planes(ctl);
    sfRenderWindow_display(ctl->ui.window);
}
