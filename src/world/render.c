#include "sol/module/gfx.h"
#include "sol/module/world.h"

void World_Render(World *world, Gfx *gfx, float alpha)
{
    forset(world, ScXform, xform)
    {
        xform->pos_draw = vec3lerp(xform->pos_last, xform->pos, alpha);
    }

    forset(world, ScView, view)
    {
        int      id    = set->dense[i];
        ScXform *xform = World_Get_Comp(world, id, ScXform);
        switch (view->kind)
        {
        case VIEW_RECT:
            Gfx_Push_Rectangle(gfx,
                               &(GfxRect){
                                   .rect  = (vec4){xform->pos_draw.x, xform->pos_draw.y, view->dims.x, view->dims.y},
                                   .color = view->color,
                               },
                               1);
            break;
        }
    }
}