//
// Created by kosenko on 8/11/24.
//

#include "general_image.h"
#include <stdlib.h>
#include <memory.h>

general_image grayscale_to_rgb(general_image image)
{
    general_image result;
    unsigned int surface = image.height * image.width;
    result.image = malloc(surface * 3 * sizeof(unsigned char));
    result.width = image.width;
    result.height = image.height;
    result.channels = 3;
    result.color_map = COLOR_MAP_RGB;
    for (int i = 0; i < 3; i++)
    {
        memcpy(result.image + i * surface, image.image, surface);
    }
    return result;
}