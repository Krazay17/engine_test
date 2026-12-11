#include "sol/module/world.h"
#include <stdio.h>

static void Pawn_Move(vec3 *vel, vec3 wishdir, float accel, float speed, float dt)
{
    if (vec3len2(wishdir) <= 1e-8f)
        return;
    vec3  final    = *vel;
    float speednow = vec3dot(*vel, wishdir);
    float speedadd = speed - speednow;

    if (speedadd > 0.0f)
    {
        float accelspeed = accel * speed * dt;
        float finaladd   = fminf(accelspeed, speedadd);
        final            = vec3add(final, vec3sca(wishdir, finaladd));
    }
    if (speednow > 0.0f)
    {
        vec3 final_lat = final;
        final_lat.y = 0;
        float speed2d = vec3len(final_lat);
        if (speed2d > 1e-8f)
        {
            vec3        target = vec3sca(wishdir, speed2d);
            const float blend  = 1.0f * dt;
            final              = vec3lerp(final, target, blend);
        }
    }
    vel->x = final.x;
    vel->z = final.z;
}

static void Pawn_Jump(vec3 *vel, float power)
{
    float delta = power - vel->y;
    if (delta < 0)
        vel->y = power;
}

void Update_Body(World *world, double dt)
{
    forset(world, ScBody, body)
    {
        int id = set->dense[i];
        if (body->kind < BODY_3D)
        {
            forc(world, id, ScXform, xform)
            {
                forc(world, id, ScCmd, cmd)
                {
                    Pawn_Move(&body->vel, cmd->wishdir, 200.0f, 200.0f, dt);
                    if (cmd->wants_jump)
                    {
                        Pawn_Jump(&body->vel, -200.0f);
                        cmd->wants_jump = false;
                    }
                }

                body->vel.y += (float)(98.1 * dt * 5.0f);
                vec3 friction = vec3sca(body->vel, 0.9f);
                body->vel.x = friction.x;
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
                default:
                }
            }
        }
        else
        {
            forc(world, id, ScXform, xform)
            {
                forc(world, id, ScCmd, cmd)
                {
                    body->vel = vec3add(body->vel, vec3sca(cmd->wishdir, 2.0f));
                }
                body->vel.y -= (float)(9.81 * dt);
                xform->pos = vec3add(xform->pos, vec3sca(body->vel, dt));
                switch (body->kind)
                {
                case BODY_RECT:
                    float bottom = xform->pos.y + body->dims.y;
                    if (bottom <= 0)
                    {
                        xform->pos.y = -body->dims.y;
                        body->vel.y  = 0;
                    }
                default:
                }
            }
        }
    }
}