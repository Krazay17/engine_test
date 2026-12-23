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
    Loader_LoadAudios(loader);

    return 0;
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
void Loader_LoadAudios(Loader *loader)
{
    loader->loaded_sounds = calloc(SOUNDKIND_COUNT, sizeof(Sound));

    SolRes res = Platform_Load_Res("music1.wav", 0);

    if (res.data)
        Sound_Parse(&loader->loaded_sounds[SOUNDKIND_MUSIC1], res.data, res.size);
}