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
        ecs->towers[i].radius = script->towers[i].radius;
    }
    ecs->tower_count = script->tower_count;
    return 0;
}

static int load_planes(ecs_t *ecs, const script_t *script)
{
    my_putstr("Loading planes...\n", 1);
    for (size_t i = 0; i < script->aircraft_count; i++) {
        ecs->planes[i].pos = script->aircrafts[i].start;
        ecs->planes[i].end = script->aircrafts[i].end;
        ecs->planes[i].speed = script->aircrafts[i].speed;
        ecs->planes[i].delay = script->aircrafts[i].delay;
        ecs->planes[i].state = WAITING;
    }
    ecs->plane_count = script->aircraft_count;
    return 0;
}

int ecs_load(ecs_t *ecs, const script_t *script)
{
    my_putstr("Loading ECS data...\n", 1);
    if (!ecs || !script) {
        print_error("ECS", "Invalid input for data loading");
        return -1;
    }
    ecs->planes = malloc(sizeof(plane_t) * script->aircraft_count);
    if (!ecs->planes) {
        print_error("ECS", "Memory allocation failed for planes");
        return -1;
    }
    ecs->towers = malloc(sizeof(tower_t) * script->tower_count);
    if (!ecs->towers) {
        free(ecs->planes);
        print_error("ECS", "Memory allocation failed for towers");
        return -1;
    }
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
    free(ecs->planes);
    free(ecs->towers);
    ecs->planes = NULL;
    ecs->towers = NULL;
    ecs->plane_count = 0;
    ecs->tower_count = 0;
}