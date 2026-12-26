/*
** EPITECH PROJECT, 2026
** Radar
** File description:
** check if planes are or not in control area
*/

#include "collision.h"

void check_one_plane(plane_t *p, ecs_t *ecs)
{
    float dist = 0;

    for (size_t j = 0; j < ecs->tower_count; j++) {
        dist = vec2_len(vec2_sub(p->pos, ecs->towers[(int)j].pos));
        if (dist <= ecs->towers[(int)j].radius)
            p->in_safe_zone = true;
        else
            p->in_safe_zone = false;
    }
}

void check_control_areas(ecs_t *ecs)
{
    plane_t *p = NULL;

    for (size_t i = 0; i < ecs->plane_count; i++) {
        p = &(ecs->planes[(int)i]);
        check_one_plane(p, ecs);
    }
}
