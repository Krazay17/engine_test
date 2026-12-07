#pragma once
#include "sol/types.h"

typedef struct GfxCtx GfxCtx;

typedef struct Gfx
{
    GfxCtx *ctx;
    u32 width;
    u32 height;
} Gfx;

int Gfx_Init(SolCore *core);
void Gfx_Deinit(Gfx *gfx);