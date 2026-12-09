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

typedef struct User
{
    int view_world;
    int view_ent;
    vec2 cursor_pos;
} User;

int User_Init(SolCore *core);
void User_Deinit(User *self);
void User_Update(SolCore *core);
void User_Render(SolCore *core, float alpha);

World *User_GetWorld(SolCore *core);