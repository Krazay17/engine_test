#include "sol/module/loader.h"
#include "sol/module/image.h"
#include "sol/module/audio.h"
#include "sol/module/model.h"
#include "sol/module/platform.h"
#include "cJSON.h"

int Loader_Init(Loader *loader)
{
    if (!loader)
        return 1;

    loader->loaded_models = calloc(MAX_MODELS, sizeof(Model));
    loader->loaded_images = calloc(MAX_IMAGES, sizeof(Image));
    loader->loaded_audios = calloc(MAX_AUDIOS, sizeof(Audio));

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
    loader->loaded_audios = calloc(AUDIOKIND_COUNT, sizeof(Audio));

    size_t size = 0;
    char  *data = Platform_Load_Res("music1.wav", &size);

    if (data)
        Audio_Parse(&loader->loaded_audios[AUDIOKIND_MUSIC1], data, size);
}