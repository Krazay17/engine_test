#pragma once
#include "sol/types.h"

typedef struct Audio
{
    void  *data;
    size_t size;
    float  length;
    u32    type;
} Audio;

typedef enum
{
    AUDIOKIND_MUSIC1,
    AUDIOKIND_COUNT,
} AudioKind;

void Audio_Parse(Audio *audio, const void *data, const size_t size);