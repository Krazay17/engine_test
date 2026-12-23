#pragma once
#include "sol/types.h"

typedef enum SoundKind SoundKind;

typedef struct Audio
{
    void *ctx;
    bool  started;
    float volume_master;
} Audio;

int  Audio_Init(Audio *audio);
void Audio_PlaySound(Audio *audio, Loader *loader, SoundKind kind);