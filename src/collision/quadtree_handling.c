/*
** EPITECH PROJECT, 2026
** radar
** File description:
** collisions
*/

#include "collision.h"

void qt_clear(quadtree_t *qt, rect_t *world)
{
    if (!qt || !world)
        return;
    qt->nodes_used = 1;
    qt->nodes[0].area = *world;
    qt->nodes[0].first_plane = QT_NO_PLANE;
    qt->nodes[0].plane_count = 0;
    qt->nodes[0].first_child = 0;
    qt->nodes[0].depth = 0;
}

static void init_child(qt_node_t *node, rect_t *p_area, int node_num)
{
    int half_width = p_area->width / 2;
    int half_height = p_area->height / 2;
    rect_t area = {0};

    area.left = p_area->left + (node_num % 2) * half_width;
    area.top = p_area->top + (node_num / 2) * half_height;
    area.width = (node_num % 2) ? p_area->width - half_width : half_width;
    area.height = (node_num / 2) ? p_area->height - half_height : half_height;
    node->area = area;
    node->first_plane = QT_NO_PLANE;
    node->plane_count = 0;
    node->first_child = 0;
}

int qt_divide(quadtree_t *qt, int node)
{
    int child_index;

    if (!qt ||  node < 0) {
        print_error("Collision", "Qt_divide bad params");
        return 84;
    }
    if (qt->nodes_used + 4 > qt->capacity) {
        print_error("Collision", "Quadtree is full, cannot divide node");
        return 84;
    }
    qt->nodes[node].first_child = qt->nodes_used;
    for (int i = 0; i < 4; i++) {
        child_index = qt->nodes_used + i;
        init_child(&(qt->nodes[child_index]), &(qt->nodes[node].area), i);
        qt->nodes[child_index].depth = qt->nodes[node].depth + 1;
    }
    qt->nodes_used += 4;
    return 0;
}
