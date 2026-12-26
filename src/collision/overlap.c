/*
** EPITECH PROJECT, 2026
** radar
** File description:
** hitbox overlap tests
*/

#include "collision.h"

int circle_overlap(const plane_t *a, const plane_t *b)
{
    vec2_t delta = vec2_sub(a->pos, b->pos);
    float min_dist = 2.0f * PLANE_RADIUS;

    return vec2_mul(delta, delta) < min_dist * min_dist;
}
