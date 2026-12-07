#pragma once
#include "sol/types.h"

#define MAX_WORLDS 4

typedef struct Gfx Gfx;
typedef struct WindowRef WindowRef;
typedef struct World World;
typedef struct SolCore
{
    bool running;
    bool debug;
    int width, height;

    uint64_t last_ticks;
    double dt;
    double accum;
    double tick_rate;
    double step_rate;

    Gfx *gfx;
    WindowRef *window_ref;

    World *worlds[MAX_WORLDS];
    int world_count;
} SolCore;

int Core_Init(SolCore *core, int width, int height, double tick_rate, double step_rate);
void Core_Deinit(SolCore *core);
bool Core_Run(SolCore *core);

World *Core_Create_World(SolCore *core);
