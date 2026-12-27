/*
** EPITECH PROJECT, 2026
** radar
** File description:
** collision system resources
*/

#include "controller.h"

int controller_init_collisions(controller_t *ctl)
{
    rect_t world = rect_create(0, 0, WORLD_WIDTH, WORLD_HEIGHT);

    my_putstr("Initialising quadtree ressources...\n", 1);
    if (qt_create(&ctl->qt, QT_MAX_NODES, ctl->ecs->plane_count, &world))
        return 84;
    ctl->neighbours = malloc(sizeof(int) * (ctl->ecs->plane_count + 1));
    if (!ctl->neighbours) {
        print_error("Controller", "Failed to allocate the query buffer");
        return 84;
    }
    return 0;
}

void controller_free_collisions(controller_t *ctl)
{
    my_putstr("Freeing quadtree ressources...\n", 1);
    qt_free(&ctl->qt);
    free(ctl->neighbours);
    ctl->neighbours = NULL;
}
