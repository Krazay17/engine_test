#include "sol/module/loader.h"

#include "sol/module/image.h"
#include "sol/module/model.h"


int Loader_Init(Loader *loader)
{
    if (!loader)
        return 1;

    loader->loaded_models = calloc(MAX_MODELS, sizeof(Model));
    loader->loaded_images = calloc(MAX_IMAGES, sizeof(Image));

    return 0;
}

void Loader_Update(Loader *loader)
{
}

void Loader_LoadModels(Loader *loader)
{
}

void Loader_LoadImages(Loader *loader)
{

}