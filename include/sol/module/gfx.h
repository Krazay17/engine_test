/*
 * File: gfx.h
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-09
 *
 */
#pragma once
#include "sol/math.h"
#include "sol/types.h"

#define MAX_RECTS 0xffff

typedef enum
{
    PIPE_TRITEST,
    PIPE_RECT,
    PIPE_COUNT,
} PipeeKind;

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

typedef struct GfxCtx GfxCtx;
typedef struct Gfx
{
    GfxCtx *ctx;
    bool    started;
    mat4    ortho;

    GfxRect *rects;
    u32      rects_count;
    u32      width;
    u32      height;
} Gfx;

int  Gfx_Init(Gfx *gfx, Platform *platform);
void Gfx_Deinit(Gfx *gfx);
void Gfx_Start(Gfx *gfx);
void Gfx_End(Gfx *gfx);
bool Gfx_Resize(Gfx *gfx, u32 width, u32 height);
void Gfx_UploadBuffers(Gfx *gfx, Loader *loader);

void Gfx_Draw_Rectangle(Gfx *gfx, const GfxRect *rects, u32 count);
void Gfx_Flush(Gfx *gfx);

static inline void Gfx_Push_Rectangle(Gfx *gfx, const GfxRect *rects, u32 count)
{
    if (gfx->rects_count >= MAX_RECTS)
        return;
    for (int i = 0; i < count; i++)
    {
        gfx->rects[gfx->rects_count++] = rects[i];
    }
}