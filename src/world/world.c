/*
 * File: world.c
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-09
 *
 */
#include "sol/module/world.h"

int World_Init(World *world)
{
    return 0;
}

void World_Deinit(World *world)
{
    free(world);
}

SystemUpdate system_updates[SYSTEMKIND_COUNT] = {
#define UPDATE_LIST(T, ...) [SYSTEMKIND_##T] = Update_##T,
    SYSTEM_LIST(UPDATE_LIST)
#undef UPDATE_LIST
};

void World_Sys_Add(World *world, SystemKind kind, SystemPhase phase)
{
    System *system                  = &world->systems[phase];
    system->update[system->count++] = system_updates[kind];
}

void World_Sys_AddAll(World *world)
{
    for (int i = 0; i < SYSTEMPHASE_COUNT; i++)
    {
        System *system = &world->systems[i];
#define REGISTER_ALL_SYSTEMS(T, P)                                                                                     \
    if (P == i)                                                                                                        \
        system->update[system->count++] = system_updates[SYSTEMKIND_##T];
        SYSTEM_LIST(REGISTER_ALL_SYSTEMS)
#undef REGISTER_ALL_SYSTEMS
    }
}

void World_Update(World *world, SystemPhase phase, double dt)
{
    for (int s = 0; s < world->systems[phase].count; s++)
        world->systems[phase].update[s](world, dt);
}

void *World_Get_CompE(World *world, int id, u64 flag)
{
    SparseSet *set = (SparseSet *)world->components[flag];
    if (set)
    {
        int idx = set->sparse[id];
        if (idx != -1)
            return ((char *)set->data) + (idx * set->data_size);
    }
    return NULL;
}

ScXform *Add_ScXform(World *world, int id)
{
    Add_Component(world, id, ScXform, xform) return xform;
}

ScBody *Add_ScBody(World *world, int id)
{
    Add_Component(world, id, ScBody, body) return body;
}

ScDebug *Add_ScDebug(World *world, int id)
{
    Add_Component(world, id, ScDebug, debug) return debug;
}

ScCmd *Add_ScCmd(World *world, int id)
{
    Add_Component(world, id, ScCmd, cmd) return cmd;
}

ScView *Add_ScView(World *world, int id)
{
    Add_Component(world, id, ScView, view) return view;
}