/*
 * File: loader.c
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-23
 *
 */
#include "sol/module/loader.h"
#include "sol/module/platform.h"

#include "sol/res/image.h"
#include "sol/res/sound.h"
#include "sol/res/model.h"
#include "cJSON.h"

int Loader_Init(Loader *loader)
{
    if (!loader)
        return 1;

    loader->loaded_models = calloc(MAX_MODELS, sizeof(Model));
    loader->loaded_images = calloc(MAX_IMAGES, sizeof(Image));
    loader->loaded_sounds = calloc(MAX_AUDIOS, sizeof(Sound));

    Loader_LoadModels(loader);
    Loader_LoadImages(loader);
    Loader_LoadSounds(loader);

    return 0;
}

void Loader_Deinit(Loader *loader)
{
    if (loader->loaded_models)
        free(loader->loaded_models);
    if (loader->loaded_images)
        free(loader->loaded_images);
    if (loader->loaded_sounds)
        free(loader->loaded_sounds);

    loader->model_count = 0;
    loader->image_count = 0;
    loader->sound_count = 0;
}

void Loader_Update(Loader *loader)
{
}

void Loader_LoadModels(Loader *loader)
{
    // size_t      len         = {0};
    // const char *model_asset = Platform_Load_Res("Cube.glb", &len);
    // cJSON      *json        = cJSON_ParseWithLength(model_asset, len);
    // const char *text        = cJSON_Print(json);
    // printf("%s\n", text);
}

void Loader_LoadImages(Loader *loader)
{
}

void Loader_LoadSounds(Loader *loader)
{
    SolRes res = Platform_Load_Res("music1.wav", 0);
    if (res.data)
    {
        // loader->loaded_sounds[SOUNDKIND_MUSIC1]
        Sound_Parse(&loader->loaded_sounds[SOUNDKIND_MUSIC1], res.data, res.size);
        Platform_Free_Res(&res);
    }
}