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
    }
    double alpha = core->accum / core->step_rate;

    printf("Dt: %f-- Accum: %f-- Alpha: %f.\n", dt, core->accum, alpha);
    printf("Tick Rate: %f\n", core->tick_rate);
    printf("Yo");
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
    free(core->worlds);
}