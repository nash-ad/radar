/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#include "controller.h"

static int allocate_memory(controller_t **ctl)
{
    *ctl = malloc(sizeof(controller_t));
    if (!(*ctl)) {
        print_error("Controller", "Failed to allocate memory for controller");
        return (84);
    }
    memset(*ctl, 0, sizeof(controller_t));
    (*ctl)->fps_clock = sfClock_create();
    (*ctl)->interface_clock = sfClock_create();
    (*ctl)->updates_clock = sfClock_create();
    if (!(*ctl)->fps_clock || !(*ctl)->interface_clock || !(*ctl)->updates_clock) {
        print_error("Controller", "Failed to create clock");
        return (84);
    }
    (*ctl)->ecs = malloc(sizeof(ecs_t));
    if (!(*ctl)->ecs) {
        print_error("Controller", "Failed to allocate memory for ECS");
        return (84);
    }
    memset((*ctl)->ecs, 0, sizeof(ecs_t));
    return 0;
}

static void init_metrics(controller_t *ctl, ecs_t *ecs)
{
    ctl->metrics = (metrics_t){0};
    ctl->metrics.total_planes = ecs->plane_count;
    ctl->metrics.planes_waiting = ecs->plane_count;
}

int controller_init(controller_t **ctl, const char *script_path)
{
    int status = 0;
    script_t script = {0};

    my_putstr("Initialising controller...\n", 1);
    if (script_load(script_path, &script))
        return 84;
    status |= allocate_memory(ctl);
    if (status)
        return 84;
    status |= ecs_load((*ctl)->ecs, &script);
    script_free(&script);
    status |= ui_load(&((*ctl)->ui));
    sfVertexArray_resize((*ctl)->ui.plane_vts, (*ctl)->ecs->plane_count * 6);
    sfVertexArray_resize((*ctl)->ui.hitbox_vts, (*ctl)->ecs->plane_count * 8);
    init_metrics(*ctl, (*ctl)->ecs);
    status |= controller_init_collisions(*ctl);
    if (status)
        return 84;
    return 0;
}

void controller_free(controller_t *ctl)
{
    if (!ctl)
        return;
    controller_free_collisions(ctl);
    ui_free(&(ctl->ui));
    ecs_free(ctl->ecs);
    if (ctl->ecs)
        free(ctl->ecs);
    if (ctl->fps_clock)
        sfClock_destroy(ctl->fps_clock);
    if (ctl->interface_clock)
        sfClock_destroy(ctl->interface_clock);
    if (ctl->updates_clock)
        sfClock_destroy(ctl->updates_clock);
    free(ctl);
}

int controller_run_simulation(controller_t *ctl)
{
    sfClock_restart(ctl->fps_clock);
    sfClock_restart(ctl->interface_clock);
    sfClock_restart(ctl->updates_clock);
    while (sfRenderWindow_isOpen(ctl->ui.window)) {
        controller_handle_input_event(ctl);
        controller_update(ctl);
        controller_render(ctl);
    }
    return 0;
}
