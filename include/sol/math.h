#pragma once

typedef struct
{
    float x, y, z;
} Vec3;

static inline Vec3 Vec3Add(const Vec3 a, const Vec3 b)
{
    return (Vec3){a.x + b.x, a.y + b.y, a.z + b.z};
}

static inline Vec3 Vec3Mul(const Vec3 a, const Vec3 b)
{
    return (Vec3){a.x * b.x, a.y * b.y, a.z * b.z};
}

static inline Vec3 Vec3Sca(const Vec3 a, const float s)
{
    return (Vec3){a.x * s, a.y * s, a.z * s};
}