/*
 * File: core.c
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-06
 *
 */
#include "sol/core.h"
#include <stdio.h>

#include "sol/module/platform.h"
#include "sol/module/loader.h"
#include "sol/module/gfx.h"
#include "sol/module/audio.h"
#include "sol/module/user.h"
#include "sol/module/world.h"

static uint64_t g_qpc_freq    = 0;
static uint64_t g_start_ticks = 0;

int Core_Init(SolCore *core, u32 width, u32 height, double tick_rate, double step_rate)
{
    g_qpc_freq    = Platform_ClockFreq();
    g_start_ticks = Platform_ClockNow();

    core->platform = calloc(1, sizeof(Platform));
    core->loader   = calloc(1, sizeof(Loader));
    core->gfx      = calloc(1, sizeof(Gfx));
    core->user     = calloc(1, sizeof(User));
    core->audio    = calloc(1, sizeof(Audio));

    int result = 0;

    result = Platform_Init(core->platform, width, height);
    if (result != 0)
        printf("Platform Init Fail %d\n", result);

    result = Loader_Init(core->loader);
    if (result != 0)
        printf("Loader Init Fail %d\n", result);

    result = Audio_Init(core->audio);
    if (result != 0)
        printf("Audio Init Fail %d\n", result);

    result = Gfx_Init(core->gfx, core->platform);
    if (result != 0)
        printf("Gfx Init Fail %d\n", result);

    result = User_Init(core->user);
    if (result != 0)
        printf("User Init Fail %d\n", result);

    core->last_ticks = g_start_ticks;
    core->tick_rate  = tick_rate;
    core->dt         = tick_rate;
    core->step_rate  = step_rate;
    core->accum      = step_rate;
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

    double dt = (double)delta / (double)g_qpc_freq;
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
        Gfx_UploadBuffers(core->gfx, core->loader);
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
    {
        World *world = core->worlds[i];
        if (world)
        {
            World_Deinit(world);
            free(world);
        }
    }
    if (core->user)
    {
        User_Deinit(core->user);
        free(core->user);
    }
    if (core->gfx)
    {
        Gfx_Deinit(core->gfx);
        free(core->gfx);
    }
    if (core->audio)
    {
        Audio_Deinit(core->audio);
        free(core->audio);
    }
    if (core->loader)
    {
        Loader_Deinit(core->loader);
        free(core->loader);
    }
    if (core->platform)
    {
        Platform_Deinit(core->platform);
        free(core->platform);
    }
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

double Core_Apptime_Get(SolCore *core)
{
    return (double)((core->last_ticks - g_start_ticks) / (double)g_qpc_freq);
}