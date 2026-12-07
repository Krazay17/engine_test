#include "sol/module/world.h"

SystemUpdate system_updates[SYSTEMKIND_COUNT] = {
#define UPDATE_LIST(T) [SYSTEMKIND_##T] = Update_##T,
SYSTEM_LIST(UPDATE_LIST)
#undef UPDATE_LIST
};

void World_Sys_Add(World *world, SystemKind kind, SystemPhase phase)
{
    System *system = &world->systems[phase];
    system->update[system->count++] = system_updates[kind];
}

ScXform *Add_ScXform(World *world, int id)
{
    Add_Component(world, id, ScXform, xform) return xform;
}

ScBody *Add_ScBody(World *world, int id)
{
    Add_Component(world, id, ScBody, body) return body;
}
