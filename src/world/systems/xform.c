#include "sol/module/world.h"

void Update_XformLast(World *world, double dt)
{
    for (int i = 0; i < MAX_ENTS; i++)
    {
        forc(world, i, ScXform, xform)
        {
            xform->pos_last = xform->pos;
        }
    }
}