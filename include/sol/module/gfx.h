#pragma once
#include "sol/types.h"

typedef enum
{
    PIPELINEKIND_TRITEST,
    PIPELINEKIND_COUNT,
} PipelineKind;

typedef struct GfxCtx GfxCtx;
typedef struct Gfx
{
    GfxCtx *ctx;
} Gfx;

int Gfx_Init(SolCore *core);
void Gfx_Deinit(Gfx *gfx);
void Gfx_Update(Gfx *gfx);

void Gfx_Resize(u32 width, u32 height);