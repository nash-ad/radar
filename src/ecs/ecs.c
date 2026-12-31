/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** main
*/

#include "ecs.h"

static int load_towers(ecs_t *ecs, const script_t *script)
{
    my_putstr("Loading towers...\n", 1);
    for (size_t i = 0; i < script->tower_count; i++) {
        ecs->towers[i].pos = script->towers[i].pos;
        ecs->towers[i].scale = script->towers[i].radius;
        ecs->towers[i].radius = script->towers[i].radius * 10.80;
    }
    ecs->tower_count = script->tower_count;
    return 0;
}

static int load_planes(ecs_t *ecs, const script_t *script)
{
    plane_t *p = NULL;
    vec2_t dir = VEC2_NULL;
    vec2_t base_corners[4] = {vec2_create(10, 10), vec2_create(-10, 10),
        vec2_create(-10, -10), vec2_create(10, -10)};

    my_putstr("Loading planes...\n", 1);
    for (size_t i = 0; i < script->aircraft_count; i++) {
        p = &(ecs->planes[i]);
        p->pos = script->aircrafts[i].start;
        p->end = script->aircrafts[i].end;
        p->speed = script->aircrafts[i].speed;
        p->delay = script->aircrafts[i].delay;
        p->state = WAITING;
        p->in_safe_zone = true;
        dir = vec2_normalize(vec2_sub(p->end, p->pos));
        dir = vec2_rotate(dir, vec2_create(0, -1), VEC2_NULL);
        for (int k = 0; k < 4; k++)
            p->corners[k] = vec2_rotate(base_corners[k], dir, VEC2_NULL);
    }
    ecs->plane_count = script->aircraft_count;
    return 0;
}

static int alloc_memory(ecs_t *ecs, const script_t *script)
{
    ecs->planes = malloc(sizeof(plane_t) * script->aircraft_count);
    if (!ecs->planes) {
        print_error("ECS", "Memory allocation failed for planes");
        return -1;
    }
    ecs->towers = malloc(sizeof(tower_t) * script->tower_count);
    if (!ecs->towers) {
        print_error("ECS", "Memory allocation failed for towers");
        return -1;
    }
    return 0;
}

int ecs_load(ecs_t *ecs, const script_t *script)
{
    if (!ecs || !script) {
        print_error("ECS", "Invalid input for data loading");
        return -1;
    }
    if (script->aircraft_count > MAX_PLANES) {
        print_error("ECS", "Config file contains too many planes");
        return -1;
    }
    my_putstr("Loading ECS data...\n", 1);
    if (alloc_memory(ecs, script))
        return -1;
    load_planes(ecs, script);
    load_towers(ecs, script);
    return 0;
}

void ecs_free(ecs_t *ecs)
{
    my_putstr("Freeing ECS data...\n", 1);
    if (!ecs) {
        print_error("ECS", "Invalid input for data freeing");
        return;
    }
    if (ecs->planes)
        free(ecs->planes);
    if (ecs->towers)
        free(ecs->towers);
    *ecs = (ecs_t){0};
}
