#include "sol/module/world.h"

void Update_View(World *world, double dt)
{
    forset(world, ScView, view)
    {
        // view->dims.x += 1.0f * dt;
    }
}