/*
** EPITECH PROJECT, 2026
** radar
** File description:
** rect functions
*/

#include "rect.h"

rect_t rect_create(int32_t t, int32_t l, int32_t w, int32_t h)
{
    return (rect_t){
        .top = t,
        .left = l,
        .width = w,
        .height = h
    };
}

bool rect_contains(const rect_t *r, const vec2_t *p)
{
    return (p->x >= r->left && p->x <= (r->left + r->width)
        && p->y >= r->top && p->y <= (r->top + r->height));
}

bool rect_intersects(const rect_t *a, const rect_t *b)
{
    int x_dont_overlap = (a->left + a->width < b->left ||
        b->left + b->width < a->left);
    int y_dont_overlap = (a->top + a->height < b->top ||
        b->top + b->height < a->top);

    return !(x_dont_overlap || y_dont_overlap);
}
