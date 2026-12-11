#pragma once
#include "sol/types.h"

#define MAX_MODELS 24
#define MAX_IMAGES 24

typedef struct Bank
{
    Model *loaded_models;
    Image *loaded_images;
} Bank;

int Bank_Init(Bank *core);
void Bank_Update(Bank *bank);