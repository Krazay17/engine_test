#include "sol/module/world.h"
#include <stdio.h>

void Update_Body(World *world, double dt)
{
    forset(world, ScBody, body)
    {
        int id = set->dense[i];
        forc(world, id, ScXform, xform)
        {
            forc(world, id, ScCmd, cmd)
            {
                body->vel = vec3add(body->vel, vec3sca(cmd->wishdir, 2.0f));
            }
            body->vel.y += (float)(9.81 * dt);
            xform->pos = vec3add(xform->pos, vec3sca(body->vel, dt));
            switch (body->kind)
            {
            case BODY_RECT:
                float bottom = xform->pos.y + body->dims.y;
                if (bottom >= 600)
                {
                    xform->pos.y = 600 - body->dims.y;
                    body->vel.y  = 0;
                }
            }
        }
    }
}