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

void subrender_towers(ui_t *ui)
{
    if (ui->display_sprites)
        sfRenderWindow_drawSprite(ui->window, ui->tower_sprite, NULL);
    if (ui->display_hitboxes)
        sfRenderWindow_drawCircleShape(ui->window, ui->control_area, NULL);
}

static void render_towers(controller_t *ctl)
{
    tower_t *t = NULL;
    sfVector2f scale = {0};

    for (size_t i = 0; i < ctl->ecs->tower_count; i++) {
        t = &(ctl->ecs->towers[i]);
        sfCircleShape_setRadius(ctl->ui.control_area, t->radius);
        sfCircleShape_setOrigin(ctl->ui.control_area,
            (sfVector2f){t->radius, t->radius});
        sfCircleShape_setPosition(ctl->ui.control_area,
            vec2_to_vector2f(t->pos));
        sfSprite_setPosition(ctl->ui.tower_sprite, vec2_to_vector2f(t->pos));
        scale = (sfVector2f){t->scale / 100 + 0.1, t->scale / 100 + 0.1};
        sfSprite_setScale(ctl->ui.tower_sprite, scale);
        subrender_towers(&(ctl->ui));
    }
}

static size_t count_flying(const ecs_t *ecs)
{
    size_t count = 0;

    for (size_t i = 0; i < ecs->plane_count; i++) {
        if (ecs->planes[i].state == FLYING)
            count++;
    }
    return count;
}

static void render_hitboxes(controller_t *ctl)
{
    sfVertex *v = NULL;
    plane_t *p = NULL;
    int order[8] = {0, 1, 1, 2, 2, 3, 3, 0};
    size_t slot = 0;

    sfVertexArray_resize(ctl->ui.hitbox_vts, count_flying(ctl->ecs) * 8);
    for (size_t i = 0; i < ctl->ecs->plane_count; i++) {
        p = &(ctl->ecs->planes[(int)i]);
        if (p->state != FLYING)
            continue;
        for (int k = 0; k < 8; k++) {
            v = sfVertexArray_getVertex(ctl->ui.hitbox_vts, slot * 8 + (size_t)k);
            v->position = vec2_to_vector2f(vec2_add(p->corners[order[k]], p->pos));
            v->color = sfColor_fromRGB(0, 255, 255);
        }
        slot++;
    }
    sfRenderWindow_drawVertexArray(ctl->ui.window, ctl->ui.hitbox_vts, NULL);
}

static void render_planes(controller_t *ctl)
{
    sfRenderStates states = sfRenderStates_default;
    vec2_t texcoords[4] = {vec2_create(0, 0), vec2_create(20, 0),
        vec2_create(20, 20), vec2_create(0, 20)};
    int order[6] = {0, 1, 2, 0, 2, 3};
    plane_t *p = NULL;
    sfVertex *v = NULL;
    size_t slot = 0;

    states.texture = ctl->ui.plane_tex;
    sfVertexArray_resize(ctl->ui.plane_vts, count_flying(ctl->ecs) * 6);
    for (size_t i = 0; i < ctl->ecs->plane_count; i++) {
        p = &(ctl->ecs->planes[(int)i]);
        if (p->state != FLYING)
            continue;
        for (int k = 0; k < 6; k++) {
            v = sfVertexArray_getVertex(ctl->ui.plane_vts, slot * 6 + (size_t)k);
            v->position = vec2_to_vector2f(vec2_add(p->corners[order[k]], p->pos));
            v->texCoords = vec2_to_vector2f(texcoords[order[k]]);
            v->color = sfColor_fromRGB(255, 255, 255);
        }
        slot++;
    }
    sfRenderWindow_drawVertexArray(ctl->ui.window, ctl->ui.plane_vts, &states);
}

void render_texts(controller_t *ctl)
{
    sfVector2f metrics_p = {10, 10};
    sfVector2f time_p = {1800, 10};
    char metrics[METRICS_STR_SIZE] = {0};
    char time[TIME_STR_SIZE] = {0};

    sfText_setPosition(ctl->ui.text, metrics_p);
    metrics_to_str(&(ctl->metrics), metrics);
    sfText_setString(ctl->ui.text, metrics);
    sfRenderWindow_drawText(ctl->ui.window, ctl->ui.text, NULL);
    sfText_setPosition(ctl->ui.text, time_p);
    time_to_str(sfTime_asSeconds(sfClock_getElapsedTime(ctl->interface_clock)),
        time);
    sfText_setString(ctl->ui.text, time);
    sfRenderWindow_drawText(ctl->ui.window, ctl->ui.text, NULL);
}

void render_scanner(ui_t *ui)
{
    sfVertex *v = sfVertexArray_getVertex(ui->scanner, 0);
    sfVector2f center = {WIN_W / 2.f, WIN_H / 2.f};
    sfRenderStates states = sfRenderStates_default;
    float vertex_position = 0;
    float vertex_angle = 0;

    states.blendMode = sfBlendAdd;
    v->position = center;
    v->color = sfColor_fromRGBA(0, 255, 90, 60);
    for (int i = 0; i <= SEGMENTS; i++) {
        vertex_position = (float)i / SEGMENTS;
        vertex_angle = ui->scan_angle - vertex_position * TRAIL;
        v = sfVertexArray_getVertex(ui->scanner, i + 1);
        v->position.x = center.x + cosf(vertex_angle) * SCAN_RADIUS;
        v->position.y = center.y + sinf(vertex_angle) * SCAN_RADIUS;
        v->color = sfColor_fromRGBA(0, 255, 90,
            (uint8_t)(230 * (1.f - vertex_position)));
    }
    sfRenderWindow_drawVertexArray(ui->window, ui->scanner, &states);
}

void controller_render(controller_t *ctl)
{
    sfColor clear_color = sfColor_fromRGB(0, 0, 0);

    sfRenderWindow_clear(ctl->ui.window, clear_color);
    sfRenderWindow_drawSprite(ctl->ui.window, ctl->ui.bg, NULL);
    render_towers(ctl);
    if (ctl->ui.display_hitboxes)
        controller_render_qt(ctl);
    if (ctl->ui.display_sprites)
        render_planes(ctl);
    if (ctl->ui.display_hitboxes)
        render_hitboxes(ctl);
    render_scanner(&(ctl->ui));
    render_texts(ctl);
    sfRenderWindow_display(ctl->ui.window);
}
