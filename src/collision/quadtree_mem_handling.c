/*
** EPITECH PROJECT, 2026
** Radar
** File description:
** quadtree
*/

#include "collision.h"

static int qt_allocate_memory(quadtree_t **qt, size_t max_nodes,
    size_t max_planes)
{
    *qt = malloc(sizeof(quadtree_t));
    if (!*qt) {
        print_error("Collision", "Failed to allocate memory for quadtree");
        return 84;
    }
    memset(*qt, 0, sizeof(quadtree_t));
    (*qt)->nodes = malloc(sizeof(qt_node_t) * max_nodes);
    if (!(*qt)->nodes) {
        print_error("Collision", "Failed to allocate memory for quadtree nodes");
        return 84;
    }
    memset((*qt)->nodes, 0, sizeof(qt_node_t) * max_nodes);
    (*qt)->next_plane = malloc(sizeof(int) * (max_planes + 1));
    if (!(*qt)->next_plane) {
        print_error("Collision", "Failed to allocate memory for plane lists");
        return 84;
    }
    return 0;
}

int qt_create(quadtree_t **qt, size_t max_nodes, size_t max_planes,
    rect_t *world)
{
    my_putstr("Creating quadtree...\n", 1);
    if (qt_allocate_memory(qt, max_nodes, max_planes) != 0) {
        qt_free(qt);
        return 84;
    }
    (*qt)->capacity = max_nodes;
    (*qt)->max_planes = max_planes;
    qt_clear(*qt, world);
    return 0;
}

void qt_free(quadtree_t **qt)
{
    if (!qt || !*qt)
        return;
    if ((*qt)->nodes)
        free((*qt)->nodes);
    free((*qt)->next_plane);
    free(*qt);
    *qt = NULL;
}
