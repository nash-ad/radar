/*
** EPITECH PROJECT, 2026
** radar
** File description:
** rect header
*/

#ifndef RECT_H
#define RECT_H

#include <stdint.h>
#include "vec2.h"
#include <stdbool.h>

typedef struct rect_s {
    int32_t top;
    int32_t left;
    int32_t width;
    int32_t height;
} rect_t;

rect_t rect_create(int32_t t, int32_t l, int32_t w, int32_t h);
bool rect_contains(const rect_t *r, const vec2_t *p);
bool rect_intersects(const rect_t *a, const rect_t *b);

#endif
