/*
 * File: user.c
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-09
 *
 */
#include "sol/module/user.h"

#include "sol/core.h"
#include "sol/module/gfx.h"
#include "sol/module/world.h"

#include <stdio.h>

static int key_map[256] = {
    [48] = SOL_KEY_0,     [49] = SOL_KEY_1,      [50] = SOL_KEY_2,     [51] = SOL_KEY_3,    [52] = SOL_KEY_4,
    [53] = SOL_KEY_5,     [54] = SOL_KEY_6,      [55] = SOL_KEY_7,     [56] = SOL_KEY_8,    [57] = SOL_KEY_9,
    ['W'] = SOL_KEY_W,    ['A'] = SOL_KEY_A,     ['S'] = SOL_KEY_S,    ['D'] = SOL_KEY_D,   [70] = SOL_KEY_F,
    [32] = SOL_KEY_SPACE, [27] = SOL_KEY_ESCAPE, [16] = SOL_KEY_SHIFT, [17] = SOL_KEY_CTRL, [18] = SOL_KEY_ALT,
    [81] = SOL_KEY_Q,     [69] = SOL_KEY_E,      [71] = SOL_KEY_G,     [9] = SOL_KEY_TAB,   [67] = SOL_KEY_C,
    [82] = SOL_KEY_R,
};

int action_map[SOL_KEY_COUNT] = {
    [SOL_KEY_0]      = SOLACTION_NONE,  //
    [SOL_KEY_1]      = SOLACTION_NONE,  //
    [SOL_KEY_2]      = SOLACTION_NONE,  //
    [SOL_KEY_3]      = SOLACTION_NONE,  //
    [SOL_KEY_4]      = SOLACTION_NONE,  //
    [SOL_KEY_5]      = SOLACTION_NONE,  //
    [SOL_KEY_6]      = SOLACTION_NONE,  //
    [SOL_KEY_7]      = SOLACTION_NONE,  //
    [SOL_KEY_8]      = SOLACTION_NONE,  //
    [SOL_KEY_9]      = SOLACTION_NONE,  //
    [SOL_KEY_W]      = SOLACTION_UP,    //
    [SOL_KEY_A]      = SOLACTION_LEFT,  //
    [SOL_KEY_S]      = SOLACTION_DOWN,  //
    [SOL_KEY_D]      = SOLACTION_RIGHT, //
    [SOL_KEY_F]      = SOLACTION_NONE,  //
    [SOL_KEY_C]      = SOLACTION_NONE,  //
    [SOL_KEY_G]      = SOLACTION_NONE,  //
    [SOL_KEY_Q]      = SOLACTION_NONE,  //
    [SOL_KEY_E]      = SOLACTION_NONE,  //
    [SOL_KEY_R]      = SOLACTION_NONE,  //
    [SOL_KEY_TAB]    = SOLACTION_NONE,  //
    [SOL_KEY_SPACE]  = SOLACTION_JUMP,  //
    [SOL_KEY_ESCAPE] = SOLACTION_NONE,  //
    [SOL_KEY_SHIFT]  = SOLACTION_NONE,  //
    [SOL_KEY_ALT]    = SOLACTION_NONE,  //
    [SOL_KEY_CTRL]   = SOLACTION_NONE,  //

};

const char *action_names[SOLACTION_COUNT] = {
    [SOLACTION_NONE]     = "SOLACTION_NONE",     //
    [SOLACTION_UP]       = "SOLACTION_UP",       //
    [SOLACTION_LEFT]     = "SOLACTION_LEFT",     //
    [SOLACTION_DOWN]     = "SOLACTION_DOWN",     //
    [SOLACTION_RIGHT]    = "SOLACTION_RIGHT",    //
    [SOLACTION_JUMP]     = "SOLACTION_JUMP",     //
    [SOLACTION_ABILITY1] = "SOLACTION_ABILITY1", //
    [SOLACTION_ABILITY2] = "SOLACTION_ABILITY2", //
};

int User_Init(SolCore *core)
{
    core->user = calloc(1, sizeof(User));
    if (!core->user)
        return 1;
    return 0;
}

void User_Deinit(User *self)
{
}

void User_Update(SolCore *core)
{
    User *user        = core->user;
    user->action_mask = 0;
    for (int i = 0; i < SOL_KEY_COUNT; i++)
    {
        ButtonState *state = &user->keys[i];
        state->just_down   = state->down && !state->was_down;
        state->just_up     = !state->down && state->was_down;
        state->was_down    = state->down;

        if (state->down)
        {
            u32 action = action_map[i];
            if (action != 0)
                user->action_mask |= (1u << action_map[i]);
        }
    }
    World *world = User_GetWorld(core);
    if (world)
    {
        forset(world, ScCmd, cmd)
        {
            if (cmd->kind == CMD_LOCALPLAYER)
            {
                Cmd_SetWishdir(cmd, user->action_mask, 0, true);
            }
        }
    }
}

void User_Render(SolCore *core, float alpha)
{
    GfxRect rect[1] = {{.rect = (vec4){0, 0, 100, 100}, .color = (vec4){1.0f, 1.0f, 1.0f, 1.0f}}};
    Gfx_Draw_Rectangle(core->gfx->ctx, rect, 1);
}

void User_OnKey(User *user, u32 code, bool down)
{
    if (code >= 256)
        return;
    printf("KeyCode: %d, Action: %s, %s\n", code, action_names[action_map[key_map[code]]], down ? "down" : "up");
    user->keys[key_map[code]].down = down;
}

void User_OnMouse(User *user, u32 code, bool down)
{
    if (code >= SOL_MOUSE_COUNT)
        return;
    user->mice[code].down = down;
}

World *User_GetWorld(SolCore *core)
{
    if (core->user->view_world < 0)
        return NULL;
    return Core_World_Get(core, core->user->view_world);
}
