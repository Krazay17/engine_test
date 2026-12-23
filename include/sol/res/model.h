#pragma once
#include "sol/types.h"

typedef struct Model
{
    u32    bone_count;
    void  *data;
    size_t size;
} Model;

typedef enum
{
    MODELDATAKIND_GLB,
} ModeldataKind;

void Model_Parse(Model *model, void *data, ModeldataKind kind);