#pragma once
#include "sol/types.h"

#define MAX_MODELS 24
#define MAX_IMAGES 24

typedef struct Image Image;
typedef struct Model Model;

typedef struct Loader
{
    Model *loaded_models;
    Image *loaded_images;
    u32    image_count;
} Loader;

int  Loader_Init(Loader *loader);
void Loader_Update(Loader *loader);
void Loader_LoadModels(Loader *loader);
void Loader_LoadImages(Loader *loader);
