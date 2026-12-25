/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#include "vec2.h"

vec2_t vec2_create(float x, float y)
{
    return (vec2_t){x, y};
}

vec2_t vec2_add(vec2_t a, vec2_t b)
{
    return (vec2_t){a.x + b.x, a.y + b.y};
}

vec2_t vec2_sub(vec2_t a, vec2_t b)
{
    return (vec2_t){a.x - b.x, a.y - b.y};
}

vec2_t vec2_scale(vec2_t v, float s)
{
    return (vec2_t){v.x * s, v.y * s};
}

float vec2_mul(vec2_t a, vec2_t b)
{
    return a.x * b.x + a.y * b.y;
}

vec2_t vec2_normalize(vec2_t v)
{
    float length = sqrtf(v.x * v.x + v.y * v.y);
    
    if (length == 0.0f) {
        return VEC2_NULL;
    }
    return (vec2_t){v.x / length, v.y / length};
}

float vec2_len(vec2_t v)
{
    return sqrtf(v.x * v.x + v.y * v.y);
}

vec2_t vec2_rotate(vec2_t v, vec2_t dir, vec2_t pivot)
{
    vec2_t temp = VEC2_NULL;
    vec2_t norm = vec2_create(-dir.y, dir.x);
    vec2_t res = VEC2_NULL;

    temp = vec2_sub(v, pivot);
    res.x = temp.x * dir.x + temp.y * norm.x;
    res.y = temp.x * dir.y + temp.y * norm.y;
    return vec2_add(res, pivot);
}
