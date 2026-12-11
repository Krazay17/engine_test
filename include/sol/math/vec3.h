#pragma once
#include <math.h>

typedef struct
{
    float x, y, z;
} vec3;

static inline vec3 vec3add(const vec3 a, const vec3 b)
{
    return (vec3){a.x + b.x, a.y + b.y, a.z + b.z};
}

static inline vec3 vec3sub(const vec3 a, const vec3 b)
{
    return (vec3){a.x - b.x, a.y - b.y, a.z - b.z};
}

static inline vec3 vec3mul(const vec3 a, const vec3 b)
{
    return (vec3){a.x * b.x, a.y * b.y, a.z * b.z};
}

static inline vec3 vec3sca(const vec3 a, const float s)
{
    return (vec3){a.x * s, a.y * s, a.z * s};
}

static inline vec3 vec3crs(const vec3 a, const vec3 b)
{
    return (vec3){
        a.y * b.z - b.y * a.z,
        a.z * b.x - b.z * a.x,
        a.x * b.y - b.x * a.y,
    };
}

static inline float vec3dot(const vec3 a, const vec3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline float vec3len2(const vec3 a)
{
    return vec3dot(a, a);
}

static inline float vec3len(const vec3 a)
{
    float l2 = vec3len2(a);
    if (l2 > 1e-8f)
        return sqrtf(l2);
    return 0.0f;
}

static inline vec3 vec3nrm(const vec3 a)
{
    float l = vec3len(a);
    if (l > 1e-8f)
        return vec3sca(a, 1.0f / l);
    return (vec3){0.0f, 0.0f, 0.0f};
}

static inline vec3 vec3lerp(const vec3 a, const vec3 b, float alpha)
{
    return (vec3){
        a.x + (b.x - a.x) * alpha,
        a.y + (b.y - a.y) * alpha,
        a.z + (b.z - a.z) * alpha,
    };
}