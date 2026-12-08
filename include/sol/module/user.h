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
    u32 local_user_count;
    vec2 cursor_pos;
} User;

int User_Init(SolCore *core);
void User_Deinit(SolCore *core);
void User_Update(SolCore *core);