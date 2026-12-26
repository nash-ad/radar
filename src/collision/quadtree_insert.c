/*
** EPITECH PROJECT, 2026
** radar
** File description:
** quadtree insertion
*/

#include "collision.h"

static void push_plane(quadtree_t *qt, int pidx, int nidx)
{
    qt->next_plane[pidx] = qt->nodes[nidx].first_plane;
    qt->nodes[nidx].first_plane = pidx;
    qt->nodes[nidx].plane_count += 1;
}

static int split_leaf(quadtree_t *qt, const plane_t *pls, int nidx)
{
    int pidx = qt->nodes[nidx].first_plane;
    int next = QT_NO_PLANE;
    int err = 0;

    if (qt_divide(qt, nidx))
        return 84;
    qt->nodes[nidx].first_plane = QT_NO_PLANE;
    qt->nodes[nidx].plane_count = 0;
    while (pidx != QT_NO_PLANE) {
        next = qt->next_plane[pidx];
        err |= search_leaf(qt, pls, pidx, nidx);
        pidx = next;
    }
    return err;
}

static int insert_plane(quadtree_t *qt, const plane_t *pls, int pidx, int nidx)
{
    const qt_node_t *node = &(qt->nodes[nidx]);

    if (node->plane_count < NODE_CAPACITY || node->depth >= QT_MAX_DEPTH
        || qt->nodes_used + 4 > qt->capacity) {
        push_plane(qt, pidx, nidx);
        return 0;
    }
    if (split_leaf(qt, pls, nidx))
        return 84;
    return search_leaf(qt, pls, pidx, nidx);
}

int search_leaf(quadtree_t *qt, const plane_t *pls, int pidx, int nidx)
{
    qt_node_t *node = &(qt->nodes[nidx]);

    if (!rect_contains(&(node->area), &(pls[pidx].pos)))
        return 0;
    if (!node->first_child)
        return insert_plane(qt, pls, pidx, nidx);
    for (int i = 0; i < 4; i++) {
        if (rect_contains(&qt->nodes[node->first_child + i].area,
            &pls[pidx].pos))
            return search_leaf(qt, pls, pidx, node->first_child + i);
    }
    return 84;
}

int qt_insert(quadtree_t *qt, const plane_t *planes, int plane)
{
    if (!qt || !planes || plane < 0 || plane >= qt->max_planes) {
        print_error("Collision", "Qt_insert bad params");
        return 84;
    }
    return search_leaf(qt, planes, plane, 0);
}
