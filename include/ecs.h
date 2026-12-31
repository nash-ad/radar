/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#ifndef ECS_H
    #define ECS_H

    #include "vec2.h"
    #include "parser.h"
    #include <stdbool.h>
    #define MAX_PLANES 10000

typedef enum plane_state_e {
    WAITING,
    FLYING,
    LANDED,
    CRASHED
} plane_state_t;

typedef struct tower_s {
    vec2_t pos;
    float radius;
    float scale;
} tower_t;

typedef struct plane_s {
    vec2_t pos;
    vec2_t end;
    float speed;
    float delay;
    vec2_t corners[4];
    plane_state_t state;
    bool in_safe_zone;
} plane_t;

typedef struct ecs_s {
    plane_t *planes;
    size_t plane_count;
    tower_t *towers;
    size_t tower_count;
} ecs_t;

int ecs_load(ecs_t *ecs, const script_t *script);
void ecs_free(ecs_t *ecs);

#endif // ECS_H
