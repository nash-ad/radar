/*
** EPITECH PROJECT, 2026
** Radar
** File description:
** quadtree
*/

#include "collision.h"

static int qt_allocate_memory(quadtree_t **qt, size_t max_nodes)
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
    return 0;
}

static void init_quadtree(quadtree_t *qt, size_t max_nodes, rect_t *world)
{
    qt->nodes[0].area = *world;
    qt->nodes_used = 1;
    qt->capacity = max_nodes;
}

int qt_create(quadtree_t **qt, size_t max_nodes, rect_t *world)
{
    my_putstr("Creating quadtree...\n", 1);
    if (qt_allocate_memory(qt, max_nodes) != 0)
        return 84;
    init_quadtree(*qt, max_nodes, world);
    return 0;
}

void qt_free(quadtree_t **qt)
{
    if (!qt || !*qt)
        return;
    if ((*qt)->nodes)
        free((*qt)->nodes);
    free(*qt);
    *qt = NULL;
}
