#pragma once
#include "sol/types.h"

#define MAX_WORLDS 4

typedef struct Gfx Gfx;
typedef struct Platform Platform;
typedef struct World World;
typedef struct SolCore
{
    bool running;
    bool debug;
    u32 width, height;

    uint64_t last_ticks;
    double dt;
    double accum;
    double tick_rate;
    double step_rate;

    Gfx *gfx;
    Platform *platform;
    User *user;

    World *worlds[MAX_WORLDS];
    int world_count;
} SolCore;

int Core_Init(SolCore *core, u32 width, u32 height, double tick_rate, double step_rate);
void Core_Deinit(SolCore *core);
bool Core_Run(SolCore *core);

World *Core_Create_World(SolCore *core);
