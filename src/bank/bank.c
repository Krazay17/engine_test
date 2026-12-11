#include "sol/module/bank.h"
#include "sol/core.h"

int Bank_Init(Bank *bank)
{
    if (!bank)
        return 1;

    bank->loaded_models = calloc(MAX_MODELS, sizeof(Model));
    bank->loaded_images = calloc(MAX_IMAGES, sizeof(Image));

    return 0;
}

void Bank_Update(Bank *bank)
{
}

void Bank_LoadModels(Bank *bank)
{
}