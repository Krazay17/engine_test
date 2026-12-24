/*
 * File: game.c
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-06
 *
 */
#include "sol/sol.h"
#include <stdio.h>

int main()
{
    SolCore core = {0};
    Core_Init(&core, 800, 600, 1.0 / 240.0, 1.0 / 60.0);

    World *game = Core_Create_World(&core);
    World_Sys_AddAll(game);

    {
        vec3 dims           = {100, 100, 0};
        int  id             = World_Create_Ent(game);
        core.user->view_ent = id;
        ScXform *xform      = Add_ScXform(game, id);
        xform->pos          = (vec3){5.0f, 5.0f, 5.0f};
        ScBody *body        = Add_ScBody(game, id);
        body->dims          = dims;
        body->kind          = BODY_RECT;
        ScView *view        = Add_ScView(game, id);
        view->kind          = VIEW_RECT;
        view->color         = (vec4){0, 1, 0, 1};
        view->dims          = dims;
        ScCmd *cmd          = Add_ScCmd(game, id);
        cmd->kind           = CMD_LOCALPLAYER;

        // ScDebug *debug = Add_ScDebug(game, id);
        // debug->Print = PRINT_POS;
    }

    for (int i = 0; i < 10; i++)
    {
        vec3 dims = (vec3){50.0f, 50.0f};
        int  id   = World_Create_Ent(game);

        ScXform *xform = Add_ScXform(game, id);
        float    x_pos = (float)rand() / (float)RAND_MAX * 800.0f;

        printf("xpos: %f\n", x_pos);
        xform->pos = (vec3){x_pos, 400.0f, 0.0f};

        ScBody *body = Add_ScBody(game, id);
        body->kind   = BODY_RECT;
        body->dims   = dims;
        float x_vel  = 1.0f - (float)rand() / (float)RAND_MAX;
        printf("xvel: %f\n", x_vel);
        body->vel = (vec3){x_vel, -500.0f};

        ScView *view = Add_ScView(game, id);
        view->kind   = VIEW_RECT;
        view->color  = (vec4){0, 1, 0, 1};
        view->dims   = dims;
    }

    Audio_ReadySounds(core.audio, core.loader);
    Audio_PlaySound(core.audio, SOUNDKIND_MUSIC1);

    while (Core_Run(&core))
    {
        // printf("%f\n", Core_Apptime_Get(&core));
        // Audio_PlayTone(core.audio, TONEKIND_SINE, sin(core.last_ticks) * 1000.0);
    }

    Core_Deinit(&core);

    return 0;
}