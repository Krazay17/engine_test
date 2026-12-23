#pragma once
#include "sol/types.h"

typedef struct Sound
{
    void  *data;
    size_t size;
    float  length;
    u32    type;
} Sound;

typedef enum SoundKind
{
    SOUNDKIND_MUSIC1,
    SOUNDKIND_COUNT,
} SoundKind;

void Sound_Parse(Sound *sound, const void *data, const size_t size);