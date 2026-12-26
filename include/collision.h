/*
** EPITECH PROJECT, 2026
** radar
** File description:
** collisions
*/

#ifndef COLLISION_H
#define COLLISION_H

#include "ecs.h"
#include "rect.h"

#define QT_MAX_DEPTH 8
#define QT_MAX_NODES (((size_t)1 << 2 * (QT_MAX_DEPTH + 1)) / 3)

#define NODE_CAPACITY 8

#define QT_NO_PLANE (-1)

#define MAX_QUERY_RETURN 12

#define WORLD_WIDTH 1920
#define WORLD_HEIGHT 1080

#define PLANE_RADIUS 10.0f
/* Largest distance between two overlapping rotated 20x20 boxes, rounded up */
#define QUERY_MARGIN 29

typedef struct qt_node_s {
    rect_t area;
    int first_plane;
    int plane_count;
    int first_child;
    int depth;
} qt_node_t;

typedef struct qt_query_s {
    int *p_ids;
    int count;
    int capacity;
    const plane_t *planes;
    const rect_t *area;
} qt_query_t;

typedef struct quadtree_s {
    qt_node_t *nodes;
    int nodes_used;
    int capacity;
    int *next_plane;
    int max_planes;
} quadtree_t;

void check_control_areas(ecs_t *ecs);

int qt_create(quadtree_t **qt, size_t max_nodes, size_t max_planes,
    rect_t *world);
void qt_free(quadtree_t **qt);
void qt_clear(quadtree_t *qt, rect_t *world);
int qt_divide(quadtree_t *qt, int node);
int qt_insert(quadtree_t *qt, const plane_t *planes, int plane);
int search_leaf(quadtree_t *qt, const plane_t *pls, int pidx, int nidx);
size_t qt_query(quadtree_t *qt, qt_query_t *query);

int circle_overlap(const plane_t *a, const plane_t *b);
int obb_overlap(const plane_t *a, const plane_t *b);

#endif
