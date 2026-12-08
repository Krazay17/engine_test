#include "sol/module/world.h"
#include <stdio.h>

void Update_Body(World *world, double dt, float alpha)
{
    for (int i = 0; i < MAX_ENTS; i++)
    {
        forc(world, i, ScBody, body)
        {
            forc(world, i, ScXform, xform)
            {
                xform->pos = Vec3Add(xform->pos, Vec3Sca(body->vel, dt));
            }
        }
    }
}