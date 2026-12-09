/*
 * File: gfx.h
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-09
 *
 */
#pragma once
#include "sol/types.h"
#include "sol/math.h"

#define MAX_RECTS 0xffff

typedef enum
{
    PIPE_TRITEST,
    PIPE_RECT,
    PIPE_COUNT,
} PipeeKind;

typedef struct GfxCtx GfxCtx;
typedef struct Gfx
{
    GfxCtx *ctx;
    bool started;
    mat4 ortho;
} Gfx;

typedef struct Vertex
{
    float pos[2];
    float color[3];
} Vertex;

typedef struct GfxRect
{
    vec4 rect;
    vec4 color;
} GfxRect;

int Gfx_Init(SolCore *core);
void Gfx_Deinit(Gfx *gfx);
void Gfx_Start(Gfx *gfx);
void Gfx_End(Gfx *gfx);

void Gfx_Resize(GfxCtx *ctx, u32 width, u32 height);

void Gfx_Draw_Rectangle(GfxCtx *ctx, const GfxRect *rects, u32 count);