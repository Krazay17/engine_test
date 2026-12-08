#pragma once
#include <math.h>

typedef struct
{
    float x, y;
} vec2;

static inline vec2 vec2add(const vec2 a, const vec2 b)
{
    return (vec2){a.x + b.x, a.y + b.y};
}

static inline vec2 vec2sub(const vec2 a, const vec2 b)
{
    return (vec2){a.x - b.x, a.y - b.y};
}

static inline vec2 vec2mul(const vec2 a, const vec2 b)
{
    return (vec2){a.x * b.x, a.y * b.y};
}

static inline vec2 vec2sca(const vec2 a, const float s)
{
    return (vec2){a.x * s, a.y * s};
}

static inline vec2 vec2crs(const vec2 a, const vec2 b)
{
    return (vec2){
        a.x * b.y - b.x * a.y,
        a.y * b.x - b.y * a.x,
    };
}

static inline float vec2dot(const vec2 a, const vec2 b)
{
    return a.x * b.x + a.y * b.y;
}

static inline float vec2len2(const vec2 a)
{
    return vec2dot(a, a);
}

static inline float vec2len(const vec2 a)
{
    float l2 = vec2len2(a);
    if (l2 > 1e-8f)
        return sqrtf(l2);
    return 0.0f;
}

static inline vec2 vec2nrm(const vec2 a)
{
    float l = vec2len(a);
    if (l > 1e-8f)
        return vec2sca(a, 1.0f / l);
    return (vec2){0.0f, 0.0f};
}