#pragma once
#include "sol/types.h"

typedef void (*WorldUpdate)(World *, double);
typedef void (*WorldDraw)(World *, double, float);

struct World
{
    int tickCount;

    WorldUpdate pre_step;
    WorldUpdate step;
    WorldUpdate post_step;
    WorldDraw draw;
};