/*
 * File: core.c
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-06
 *
 */
#include "sol/core.h"
#include <stdio.h>

#include "sol/module/bank.h"
#include "sol/module/gfx.h"
#include "sol/module/platform.h"
#include "sol/module/user.h"
#include "sol/module/world.h"

int Core_Init(SolCore *core, u32 width, u32 height, double tick_rate, double step_rate)
{
    int result     = 0;
    core->platform = calloc(1, sizeof(Platform));
    core->gfx      = calloc(1, sizeof(Gfx));
    core->user     = calloc(1, sizeof(User));
    core->bank     = calloc(1, sizeof(Bank));

    result = Platform_Init(core->platform, width, height);
    result = Gfx_Init(core->gfx, core->platform);
    result = User_Init(core->user);
    result = Bank_Init(core->bank);

    core->last_ticks = Platform_ClockNow();
    core->tick_rate  = tick_rate;
    core->step_rate  = step_rate;
    core->accum      = step_rate;
    core->dt         = tick_rate;
    core->running    = true;

    return result;
}

static void Core_Worlds_Update(SolCore *core, SystemPhase phase, double dt)
{
    for (int i = 0; i < core->world_count; i++)
    {
        World *world = core->worlds[i];
        if (world)
            World_Update(world, phase, dt);
    }
}

static float Get_Dt(u64 *last_ticks)
{
    uint64_t now   = Platform_ClockNow();
    uint64_t delta = now - *last_ticks;
    *last_ticks    = now;

    double dt = (double)delta / (double)Platform_ClockFreq();
    if (dt > 0.25)
        dt = 0.25;
    return dt;
}

bool Core_Run(SolCore *core)
{
    if (!core || !Platform_Update(core->platform, core->user))
        return false;

    double dt = Get_Dt(&core->last_ticks);
    core->dt  = dt;
    core->accum += dt;

    User_Update(core);

    Core_Worlds_Update(core, SYSTEMPHASE_PRE, dt);
    while (core->accum >= core->step_rate)
    {
        core->accum -= core->step_rate;
        Core_Worlds_Update(core, SYSTEMPHASE_STEP, core->step_rate);
    }
    double alpha = core->accum / core->step_rate;
    Core_Worlds_Update(core, SYSTEMPHASE_POST, dt);

    if (core->gfx && Gfx_Resize(core->gfx, core->platform->width, core->platform->height))
    {
        Gfx_Start(core->gfx);
        World *world = User_GetWorld(core);
        if (world)
            World_Render(world, core->gfx, alpha);
        User_Render(core, alpha);
        Gfx_Flush(core->gfx);
        Gfx_End(core->gfx);
    }

    Platform_Sleep(core->tick_rate);
    return true;
}

void Core_Deinit(SolCore *core)
{
    for (int i = 0; i < core->world_count; i++)
        World_Deinit(core->worlds[i]);
    User_Deinit(core->user);
    Gfx_Deinit(core->gfx);
    Platform_Deinit(core->platform);
}

World *Core_Create_World(SolCore *core)
{
    World *world = calloc(1, sizeof(World));
    if (world)
    {
        World_Init(world);
        core->worlds[core->world_count++] = world;
        return world;
    }
    return NULL;
}

World *Core_World_Get(SolCore *core, u32 idx)
{
    if (idx + 1 > core->world_count)
        return NULL;
    return core->worlds[idx];
}