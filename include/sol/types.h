/*
 * File: types.h
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-09
 * 
 */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef struct SolCore  SolCore;
typedef struct Gfx      Gfx;
typedef struct Platform Platform;
typedef struct User     User;
typedef struct World    World;

typedef enum
{
    SOLACTION_NONE,
    SOLACTION_UP,
    SOLACTION_LEFT,
    SOLACTION_DOWN,
    SOLACTION_RIGHT,
    SOLACTION_JUMP,
    SOLACTION_ABILITY1,
    SOLACTION_ABILITY2,
    SOLACTION_COUNT,
} SolActions;