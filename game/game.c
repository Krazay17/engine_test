/*
 * File: game.c
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-06
 *
 */
#include <stdio.h>
#include "sol/sol.h"

int main()
{
    SolCore core = {0};
    Core_Init(&core, 800, 600, 1.0 / 240.0, 1.0 / 60.0);

    World *game = Core_Create_World(&core);
    World_Sys_AddAll(game);
    int dude = World_Create_Ent(game);
    ScXform *xform = Add_ScXform(game, dude);
    xform->pos = (Vec3){5.0f, 5.0f, 5.0f};
    ScBody *body = Add_ScBody(game, dude);
    body->vel = (Vec3){1.0f, 1.0f, 1.0f};

    // printf("Dot: %f\n", Vec3Dot((Vec3){0.0f, 1.0f, 0.0f}, Vec3Nrm((Vec3){0.0f, -1.0f, 1.0f})));
    // printf("Nrm: %f\n", Vec3Nrm((Vec3){24.0f, 12.0f, 19.0f}).x);

    while (Core_Run(&core))
    {
        //printf("Ent: %d, X: %f, Y: %f, Z: %f\n", dude, xform->pos.x, xform->pos.y, xform->pos.z);
    }
    return 0;
}