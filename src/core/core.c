/*
 * File: core.c
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-06
 *
 */
#include <stdlib.h>
#include <stdio.h>
#include "sol/core.h"

#include "sol/module/gfx.h"
#include "sol/module/platform.h"
#include "sol/module/world.h"

void Core_World_Update(SolCore *core, SystemPhase phase, double dt, float alpha);

bool Core_Run(SolCore *core)
{
    if (!Platform_Update(core))
        return false;
    uint64_t now = Platform_ClockNow();
    uint64_t delta = now - core->last_ticks;
    core->last_ticks = now;

    double dt = (double)delta / (double)Platform_ClockFreq();
    if (dt > 0.25)
        dt = 0.25;

    core->dt = dt;
    core->accum += dt;

    while (core->accum >= core->step_rate)
    {
        core->accum -= core->step_rate;
        Core_World_Update(core, SYSTEMPHASE_STEP, dt, 0.0f);
    }
    double alpha = core->accum / core->step_rate;
    Core_World_Update(core, SYSTEMPHASE_POST, dt, alpha);

    // printf("Dt: %f-- Accum: %f-- Alpha: %f.\n", dt, core->accum, alpha);
    // printf("Tick Rate: %f\n", core->tick_rate);
    Platform_Sleep(core->tick_rate);
    return true;
}

int Core_Init(SolCore *core, int width, int height, double tick_rate, double step_rate)
{
    core->width = width;
    core->height = height;

    int result = 0;
    result = Platform_Init(core);
    // result = Gfx_Init(core);

    core->last_ticks = Platform_ClockNow();
    core->tick_rate = tick_rate;
    core->step_rate = step_rate;
    core->accum = step_rate;
    core->dt = tick_rate;
    core->running = true;

    return result;
}

void Core_Deinit(SolCore *core)
{
    free(core->gfx);
    free(core->window_ref);
    for (int i = 0; i < core->world_count; i++)
        free(core->worlds[i]);
}

World *Core_Create_World(SolCore *core)
{
    World *world = calloc(1, sizeof(World));
    core->worlds[core->world_count++] = world;
    return world;
}

void Core_World_Update(SolCore *core, SystemPhase phase, double dt, float alpha)
{
    for (int i = 0; i < core->world_count; i++)
    {
        World *world = core->worlds[i];
        for (int s = 0; s < world->systems[phase].count; s++)
            world->systems[phase].update[s](world, dt, alpha);
    }
}
