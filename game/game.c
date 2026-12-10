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

    printf("WorldCount: %d\n", core.world_count);
    core.user->view_world = 0;

    {
        vec3 dims           = {100, 100, 0};
        int  id             = World_Create_Ent(game);
        core.user->view_ent = id;
        ScXform *xform      = Add_ScXform(game, id);
        xform->pos          = (vec3){5.0f, 5.0f, 5.0f};
        ScBody *body        = Add_ScBody(game, id);
        body->dims          = dims;
        body->vel           = (vec3){1.0f, 1.0f, 1.0f};
        body->kind          = BODY_RECT;
        ScView *view        = Add_ScView(game, id);
        view->kind          = VIEW_RECT;
        view->color         = (vec4){1, 1, 1, 1};
        view->dims          = dims;
        ScCmd *cmd          = Add_ScCmd(game, id);
        cmd->kind           = CMD_LOCALPLAYER;

        // ScDebug *debug = Add_ScDebug(game, id);
        // debug->Print = PRINT_POS;
    }

    while (Core_Run(&core))
    {
    }

    Core_Deinit(&core);

    return 0;
}