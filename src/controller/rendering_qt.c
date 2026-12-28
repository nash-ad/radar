/*
** EPITECH PROJECT, 2026
** radar
** File description:
** quadtree debug rendering
*/

#include "controller.h"

static void add_line(sfVertexArray *vts, vec2_t from, vec2_t to)
{
    sfVertex v = {.position = {from.x, from.y},
        .color = sfColor_fromRGBA(255, 255, 0, 160)};

    sfVertexArray_append(vts, v);
    v.position = (sfVector2f){to.x, to.y};
    sfVertexArray_append(vts, v);
}

static void add_border(sfVertexArray *vts, const rect_t *area)
{
    float left = area->left + 0.5f;
    float top = area->top + 0.5f;
    float right = area->left + area->width - 0.5f;
    float bottom = area->top + area->height - 0.5f;

    add_line(vts, vec2_create(left, top), vec2_create(right, top));
    add_line(vts, vec2_create(right, top), vec2_create(right, bottom));
    add_line(vts, vec2_create(right, bottom), vec2_create(left, bottom));
    add_line(vts, vec2_create(left, bottom), vec2_create(left, top));
}

static void add_cross(sfVertexArray *vts, const quadtree_t *qt,
    const qt_node_t *node)
{
    const rect_t *area = &node->area;
    const rect_t *last = &qt->nodes[node->first_child + 3].area;

    add_line(vts, vec2_create(last->left, area->top),
        vec2_create(last->left, area->top + area->height));
    add_line(vts, vec2_create(area->left, last->top),
        vec2_create(area->left + area->width, last->top));
}

void controller_render_qt(controller_t *ctl)
{
    const quadtree_t *qt = ctl->qt;

    sfVertexArray_clear(ctl->ui.qt_vts);
    add_border(ctl->ui.qt_vts, &qt->nodes[0].area);
    for (int i = 0; i < qt->nodes_used; i++) {
        if (qt->nodes[i].first_child)
            add_cross(ctl->ui.qt_vts, qt, &qt->nodes[i]);
    }
    sfRenderWindow_drawVertexArray(ctl->ui.window, ctl->ui.qt_vts, NULL);
}
