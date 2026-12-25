/*
** EPITECH PROJECT, 2026
** radar
** File description:
** update 
*/

#include "controller.h"

static void update_planes_metrics(controller_t *ctl)
{
    plane_state_t state;

    ctl->metrics.planes_waiting = 0;
    ctl->metrics.planes_flying = 0;
    ctl->metrics.planes_landed = 0;
    ctl->metrics.planes_crashed = 0;
    for (size_t i = 0; i < ctl->ecs->plane_count; i++) {
        state = ctl->ecs->planes[(int)i].state;
        if (state == WAITING)
            ctl->metrics.planes_waiting++;
        if (state == FLYING)
            ctl->metrics.planes_flying++;
        if (state == LANDED)
            ctl->metrics.planes_landed++;
        if (state == CRASHED)
            ctl->metrics.planes_crashed++;
    }
}

static void update_metrics(controller_t *ctl)
{
    float elapsed_time = sfTime_asSeconds(sfClock_getElapsedTime(ctl->fps_clock));

    ctl->metrics.frames += 1;
    if (elapsed_time >= 0.5) {
        ctl->metrics.fps = ctl->metrics.frames / elapsed_time;
        ctl->metrics.frames = 0;
        sfClock_restart(ctl->fps_clock);
    }
    update_planes_metrics(ctl);
}

void update_plane_states(controller_t *ctl)
{
    plane_state_t *state = NULL;
    plane_t *p = NULL;
    float time = sfTime_asSeconds(sfClock_getElapsedTime(ctl->interface_clock));

    for (size_t i = 0; i < ctl->ecs->plane_count; i++) {
        p = &(ctl->ecs->planes[(int)i]);
        state = &(p->state);
        if (*state == WAITING && time >= ctl->ecs->planes[i].delay)
            *state = FLYING;
        if (vec2_len(vec2_sub(p->pos, p->end)) <= 10.0)
            *state = LANDED;
    }
}

void controller_purge_planes(controller_t *ctl)
{
    plane_state_t state;

    for (size_t i = 0; i < ctl->ecs->plane_count; i++) {
        state = ctl->ecs->planes[(int)i].state;
        if (state != LANDED && state != CRASHED)
            continue;
        ctl->ecs->planes[(int)i] =
            ctl->ecs->planes[(int)ctl->ecs->plane_count - 1];
        ctl->ecs->plane_count -= 1;
    }
    sfVertexArray_resize(ctl->ui.plane_vts, ctl->ecs->plane_count * 6);
    sfVertexArray_resize(ctl->ui.hitbox_vts, ctl->ecs->plane_count * 8);
}

void move_planes(ecs_t *ecs, float delta_time)
{
    vec2_t dir = VEC2_NULL;
    plane_t *p = NULL;

    for (size_t i = 0; i < ecs->plane_count; i++) {
        p = &(ecs->planes[(int)i]);
        if (p->state != FLYING)
            continue;
        dir = vec2_normalize(vec2_sub(p->end, p->pos));
        p->pos = vec2_add(p->pos, vec2_scale(dir, p->speed * delta_time));
    }
}

int controller_update(controller_t *ctl)
{
    ctl->delta_time = sfTime_asSeconds(sfClock_restart(ctl->updates_clock));
    update_plane_states(ctl);
    move_planes(ctl->ecs, ctl->delta_time);
    update_metrics(ctl);
    controller_purge_planes(ctl);
    return 0;
}
