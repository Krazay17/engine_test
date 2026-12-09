#pragma once
#include <math.h>
#include <string.h>

typedef float mat4[4][4];

static inline void mat4ortho(mat4 out, float left, float right, float bottom, float top, float zNear, float zFar)
{
    memset(out, 0, sizeof(mat4));
    out[0][0] = 2.0f / (right - left);
    out[1][1] = 2.0f / (top - bottom);
    out[2][2] = -2.0f / (zFar - zNear);
    out[3][0] = -(right + left) / (right - left);
    out[3][1] = -(top + bottom) / (top - bottom);
    out[3][2] = -(zFar + zNear) / (zFar - zNear);
    out[3][3] = 1.0f;
}