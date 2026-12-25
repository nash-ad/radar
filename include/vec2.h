#ifndef VEC2_H
#define VEC2_H

#include <math.h>

typedef struct vec2_s {
    float x;
    float y;
} vec2_t;

#define VEC2_NULL (vec2_t){0}

vec2_t vec2_create(float x, float y);
vec2_t vec2_add(vec2_t a, vec2_t b);
vec2_t vec2_sub(vec2_t a, vec2_t b);
vec2_t vec2_scale(vec2_t v, float s);
float vec2_mul(vec2_t a, vec2_t b);
vec2_t vec2_normalize(vec2_t v);
float vec2_len(vec2_t v);
vec2_t vec2_rotate(vec2_t v, vec2_t dir, vec2_t pivot);

#endif // VEC2_H
