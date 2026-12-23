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

// TODO: Move to more concrete debug
#include <stdio.h>

typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef struct SolCore  SolCore;
typedef struct Platform Platform;
typedef struct Gfx      Gfx;
typedef struct Audio    Audio;
typedef struct User     User;
typedef struct World    World;
typedef struct Loader   Loader;

typedef enum
{
    SOLRESFLAG_NONE          = 0,
    SOLRESFLAG_HEAP          = (1u << 0),
    SOLRESFLAG_ADDTERMINATOR = (1u << 1),
} SolResFlags;
typedef struct SolRes
{
    const void *data;
    size_t      size;
    u32         flags;
} SolRes;

typedef enum
{
    SOLACTION_NONE,
    SOLACTION_FWD,
    SOLACTION_LEFT,
    SOLACTION_BWD,
    SOLACTION_RIGHT,
    SOLACTION_JUMP,
    SOLACTION_ABILITY1,
    SOLACTION_ABILITY2,
    SOLACTION_COUNT,
} SolActions;
