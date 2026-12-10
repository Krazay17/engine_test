/*
 * File: user.h
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-08
 *
 */
#pragma once

#include "sol/types.h"
#include "sol/math.h"

typedef enum
{
    SOL_KEY_NONE,
    SOL_KEY_0,
    SOL_KEY_1,
    SOL_KEY_2,
    SOL_KEY_3,
    SOL_KEY_4,
    SOL_KEY_5,
    SOL_KEY_6,
    SOL_KEY_7,
    SOL_KEY_8,
    SOL_KEY_9,

    SOL_KEY_W,
    SOL_KEY_A,
    SOL_KEY_S,
    SOL_KEY_D,
    SOL_KEY_F,
    SOL_KEY_C,
    SOL_KEY_G,
    SOL_KEY_Q,
    SOL_KEY_E,
    SOL_KEY_R,
    SOL_KEY_TAB,
    SOL_KEY_SPACE,
    SOL_KEY_ESCAPE,
    SOL_KEY_SHIFT,
    SOL_KEY_ALT,
    SOL_KEY_CTRL,
    SOL_KEY_COUNT
} SolKey;
typedef enum
{
    SOL_MOUSE_LEFT,
    SOL_MOUSE_RIGHT,
    SOL_MOUSE_MIDDLE,
    SOL_MOUSE_COUNT
} SolMouseButton;

typedef struct
{
    bool down;
    bool was_down;
    bool just_down;
    bool just_up;
} ButtonState;
typedef struct User
{
    int view_world;
    int view_ent;
    vec2 cursor_pos;
    ButtonState keys[SOL_KEY_COUNT];
    ButtonState mice[SOL_MOUSE_COUNT];
    u32 action_mask;
} User;

int User_Init(SolCore *core);
void User_Deinit(User *self);
void User_Update(SolCore *core);
void User_Render(SolCore *core, float alpha);

void User_OnKey(User *user, u32 code, bool down);
void User_OnMouse(User *user, u32 code, bool down);
World *User_GetWorld(SolCore *core);