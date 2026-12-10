#pragma once
#include <math.h>

typedef struct
{
    float x, y, z, w;
} vec4;

static inline vec4 vec4add(const vec4 a, const vec4 b)
{
    return (vec4){a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w};
}

static inline vec4 vec4sub(const vec4 a, const vec4 b)
{
    return (vec4){a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w};
}

static inline vec4 vec4mul(const vec4 a, const vec4 b)
{
    return (vec4){a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w};
}

static inline vec4 vec4sca(const vec4 a, const float s)
{
    return (vec4){a.x * s, a.y * s, a.z * s, a.w * s};
}

static inline vec4 vec4crs(const vec4 a, const vec4 b)
{
    return (vec4){
        a.y * b.z - b.y * a.z,
        a.z * b.x - b.z * a.x,
        a.x * b.y - b.x * a.y,
        0.0f,
    };
}

static inline float vec4dot(const vec4 a, const vec4 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

static inline float vec4len2(const vec4 a)
{
    return vec4dot(a, a);
}

static inline float vec4len(const vec4 a)
{
    float l2 = vec4len2(a);
    if (l2 > 1e-8f)
        return sqrtf(l2);
    return 0.0f;
}

static inline vec4 vec4nrm(const vec4 a)
{
    float l = vec4len(a);
    if (l > 1e-8f)
        return vec4sca(a, 1.0f / l);
    return (vec4){0.0f, 0.0f, 0.0f, 0.0f};
}