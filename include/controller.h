/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#ifndef CONTROLLER_H
#define CONTROLLER_H
#include "stdint.h"
#include "ecs.h"
#include <SFML/System.h>

typedef struct metrics_s {
    uint8_t fps;
    uint32_t planes_waiting;
    uint32_t planes_flying;
    uint32_t planes_landed;
    uint32_t planes_crashed;
    uint32_t total_planes;
} metrics_t;

typedef struct controller_s {
    sfClock *clock;
    metrics_t metrics;
    ecs_t ecs;
} controller_t;

#endif // CONTROLLER_H