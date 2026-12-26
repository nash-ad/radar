/*
** EPITECH PROJECT, 2026
** radar
** File description:
** collision system
*/

#include "controller.h"

static int can_collide(const plane_t *p)
{
    return p->state == FLYING && !p->in_safe_zone;
}

static void crash_plane(controller_t *ctl, plane_t *p)
{
    if (p->state != FLYING)
        return;
    p->state = CRASHED;
    ctl->metrics.planes_flying--;
    ctl->metrics.planes_crashed++;
}

static int fill_quadtree(controller_t *ctl)
{
    rect_t world = rect_create(0, 0, WORLD_WIDTH, WORLD_HEIGHT);
    int err = 0;

    qt_clear(ctl->qt, &world);
    for (size_t i = 0; i < ctl->ecs->plane_count; i++) {
        if (can_collide(&ctl->ecs->planes[i]))
            err |= qt_insert(ctl->qt, ctl->ecs->planes, (int)i);
    }
    return err;
}

static void check_plane(controller_t *ctl, int id)
{
    plane_t *p = &ctl->ecs->planes[id];
    rect_t area = rect_create((int)floorf(p->pos.y) - QUERY_MARGIN,
        (int)floorf(p->pos.x) - QUERY_MARGIN,
        2 * QUERY_MARGIN + 1, 2 * QUERY_MARGIN + 1);
    qt_query_t query = {ctl->neighbours, 0, (int)ctl->ecs->plane_count,
        ctl->ecs->planes, &area};
    size_t found = qt_query(ctl->qt, &query);

    for (size_t k = 0; k < found; k++) {
        if (ctl->neighbours[k] == id
            || !circle_overlap(p, &ctl->ecs->planes[ctl->neighbours[k]]))
            continue;
        crash_plane(ctl, p);
        crash_plane(ctl, &ctl->ecs->planes[ctl->neighbours[k]]);
    }
}

int controller_check_collisions(controller_t *ctl)
{
    check_control_areas(ctl->ecs);
    if (fill_quadtree(ctl))
        return 84;
    for (size_t i = 0; i < ctl->ecs->plane_count; i++) {
        if (can_collide(&ctl->ecs->planes[i]))
            check_plane(ctl, (int)i);
    }
    return 0;
}
