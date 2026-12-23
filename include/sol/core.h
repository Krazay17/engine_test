/*
 * File: core.h
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-09
 *
 */
#pragma once
#include "sol/types.h"

#define MAX_WORLDS 4

typedef struct Gfx      Gfx;
typedef struct Platform Platform;
typedef struct World    World;
typedef struct SolCore
{
    bool running;
    bool debug;

    uint64_t last_ticks;
    double   dt;
    double   accum;
    double   tick_rate;
    double   step_rate;

    Gfx      *gfx;
    Audio    *audio;
    Platform *platform;
    User     *user;
    Loader   *loader;

    World *worlds[MAX_WORLDS];
    int    world_count;
} SolCore;

int    Core_Init(SolCore *core, u32 width, u32 height, double tick_rate, double step_rate);
void   Core_Deinit(SolCore *core);
bool   Core_Run(SolCore *core);
double Core_Apptime_Get(SolCore *core);

World *Core_Create_World(SolCore *core);
World *Core_World_Get(SolCore *core, u32 idx);