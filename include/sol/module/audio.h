#pragma once
#include "sol/types.h"

typedef struct Audio
{
    void *ctx;
    bool  started;
    float volume_master;
} Audio;

typedef enum
{
    TONEKIND_SINE,
    TONEKIND_COUNT,
} ToneKinds;

int  Audio_Init(Audio *audio);
void Audio_Deinit(Audio *audio);
void Audio_PlaySound(Audio *audio, u32 kind);
void Audio_ReadySounds(Audio *audio, Loader *loader);
void Audio_PlayTone(Audio *audio, u32 kind, double freq);