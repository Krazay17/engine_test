/*
 * File: sound.h
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-23
 * 
 */
#pragma once
#include "sol/types.h"

typedef struct Sound
{
    float *pcm;
    u32    frames;
    u32    channels;
    u32    sample_rate;
} Sound;

typedef enum
{
    SOUNDKIND_MUSIC1,
    SOUNDKIND_COUNT,
} SoundKind;

void Sound_Parse(Sound *sound, const void *data, const size_t size);