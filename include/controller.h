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
#include <CSFML/System.h>
#include "ui.h"
#include "utils.h"
#include "parser.h"
#include "collision.h"

#define METRICS_STR_SIZE 128
#define TIME_STR_SIZE 16
#define TIME_MAX_SECONDS 99999999.0f

typedef struct metrics_s {
    uint32_t fps;
    uint32_t frames;
    uint32_t planes_waiting;
    uint32_t planes_flying;
    uint32_t planes_landed;
    uint32_t planes_crashed;
    uint32_t total_planes;
} metrics_t;

typedef struct controller_s {
    sfClock *fps_clock;
    sfClock *interface_clock;
    sfClock *updates_clock;
    float delta_time;
    metrics_t metrics;
    ecs_t *ecs;
    ui_t ui;
    quadtree_t *qt;
    int *neighbours;
    sfEvent evt;
} controller_t;

int controller_init(controller_t **ctl, const char *script_path);
void controller_free(controller_t *ctl);

int controller_run_simulation(controller_t *ctl);
int controller_update(controller_t *ctl);
void controller_purge_planes(controller_t *ctl);

int controller_init_collisions(controller_t *ctl);
void controller_free_collisions(controller_t *ctl);
int controller_check_collisions(controller_t *ctl);

void controller_render(controller_t *ctl);
void controller_render_qt(controller_t *ctl);
void controller_handle_input_event(controller_t *ctl);

void metrics_to_str(const metrics_t *metrics, char *str);
void time_to_str(float seconds, char *str);

#endif
