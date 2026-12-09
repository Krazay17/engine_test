#include "sol/module/world.h"
#include <stdio.h>

void Update_Debug(World *world, double dt, float alpha)
{
    return;
    for (int i =0;i<MAX_ENTS;i++)
    {
        forc(world, i, ScDebug, debug)
        {
            switch(debug->Print)
            {
                case PRINT_POS:
                forc(world, i, ScXform, xform)
                {
                    printf("X: %f, Y: %f, Z: %f\n", xform->pos.x, xform->pos.y, xform->pos.z);
                }
            }
        }
    }
}