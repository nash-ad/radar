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
    (*ctl)->clock = sfClock_create();
    if (!(*ctl)->clock) {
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
    sfVertexArray_resize((*ctl)->ui.vertices, (*ctl)->ecs->plane_count * 6);
    (*ctl)->metrics = (metrics_t){0};
    if (status)
        return 84;
    return 0;
}

void controller_free(controller_t *ctl)
{
    if (!ctl)
        return;
    ui_free(&(ctl->ui));
    ecs_free(ctl->ecs);
    if (ctl->ecs)
        free(ctl->ecs);
    if (ctl->clock)
        sfClock_destroy(ctl->clock);
    free(ctl);
}

int controller_run_simulation(controller_t *ctl)
{
    while (sfRenderWindow_isOpen(ctl->ui.window)) {
        controller_handle_input_event(ctl);
        controller_render(ctl);
    }
    return 0;
}
