#pragma once
#include "sol/types.h"

typedef struct Image
{
    u32    format;
    u32    width;
    u32    height;
    void  *data;
    size_t size;
} Image;

typedef enum
{
    IMAGEDATAKIND_PNG,
} ImagedataKind;

void Image_Parse(Image *image, void *data, ImagedataKind kind);
