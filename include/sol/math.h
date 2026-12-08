#pragma once
#include <math.h>

typedef struct
{
    float x, y, z;
} Vec3;

static inline Vec3 Vec3Add(const Vec3 a, const Vec3 b)
{
    return (Vec3){a.x + b.x, a.y + b.y, a.z + b.z};
}

static inline Vec3 Vec3Sub(const Vec3 a, const Vec3 b)
{
    return (Vec3){a.x - b.x, a.y - b.y, a.z - b.z};
}

static inline Vec3 Vec3Mul(const Vec3 a, const Vec3 b)
{
    return (Vec3){a.x * b.x, a.y * b.y, a.z * b.z};
}

static inline Vec3 Vec3Sca(const Vec3 a, const float s)
{
    return (Vec3){a.x * s, a.y * s, a.z * s};
}

static inline Vec3 Vec3Crs(const Vec3 a, const Vec3 b)
{
    return (Vec3){
        a.y * b.z - b.y * a.z,
        a.z * b.x - b.z * a.x,
        a.x * b.y - b.x * a.y,
    };
}

static inline float Vec3Dot(const Vec3 a, const Vec3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline float Vec3Len2(const Vec3 a)
{
    return Vec3Dot(a, a);
}

static inline float Vec3Len(const Vec3 a)
{
    float l2 = Vec3Len2(a);
    if (l2 > 1e-8f)
        return sqrtf(l2);
    return 0.0f;
}

static inline Vec3 Vec3Nrm(const Vec3 a)
{
    float l = Vec3Len(a);
    if (l > 1e-8f)
        return Vec3Sca(a, 1.0f / l);
    return (Vec3){0.0f, 0.0f, 0.0f};
}