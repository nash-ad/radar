/*
** EPITECH PROJECT, 2026
** radar
** File description:
** quadtree query
*/

#include "collision.h"

static void collect_leaf(const quadtree_t *qt, const qt_node_t *node,
    qt_query_t *res)
{
    for (int id = node->first_plane; id != QT_NO_PLANE;
        id = qt->next_plane[id]) {
        if (res->count >= res->capacity)
            return;
        if (rect_contains(res->area, &(res->planes[id].pos))) {
            res->p_ids[res->count] = id;
            res->count++;
        }
    }
}

static void query_node(const quadtree_t *qt, int nidx, qt_query_t *res)
{
    const qt_node_t *node = &(qt->nodes[nidx]);

    if (res->count >= res->capacity)
        return;
    if (!rect_intersects(&(node->area), res->area))
        return;
    if (!node->first_child) {
        collect_leaf(qt, node, res);
        return;
    }
    for (int i = 0; i < 4; i++)
        query_node(qt, node->first_child + i, res);
}

size_t qt_query(quadtree_t *qt, qt_query_t *query)
{
    if (!query)
        return 0;
    query->count = 0;
    if (!qt || !query->p_ids || !query->planes || !query->area
        || query->capacity <= 0)
        return 0;
    query_node(qt, 0, query);
    return (size_t)query->count;
}
