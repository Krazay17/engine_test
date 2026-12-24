#pragma once
#include "sol/types.h"

#define MAX_MODELS 24
#define MAX_IMAGES 24
#define MAX_AUDIOS 24

typedef struct Image Image;
typedef struct Model Model;
typedef struct Sound Sound;

typedef struct Loader
{
    Model *loaded_models;
    u32    model_count;

    Image *loaded_images;
    u32    image_count;

    Sound *loaded_sounds;
    u32    sound_count;
} Loader;

int  Loader_Init(Loader *loader);
void  Loader_Deinit(Loader *loader);
void Loader_Update(Loader *loader);
void Loader_LoadModels(Loader *loader);
void Loader_LoadImages(Loader *loader);
void Loader_LoadSounds(Loader *loader);

