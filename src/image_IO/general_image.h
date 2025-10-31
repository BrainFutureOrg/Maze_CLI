//
// Created by kosenko on 8/11/24.
//

#ifndef BIO_CYPHER_TEST0_GENERAL_IMAGE_H
#define BIO_CYPHER_TEST0_GENERAL_IMAGE_H

typedef enum
{
    COLOR_MAP_UNDEFINED,
    COLOR_MAP_RGB,
    COLOR_MAP_GRAYSCALE,
    COLOR_MAP_BINARY
} color_map;

typedef struct
{
    unsigned char *image; //indexes: channel, row, column
    unsigned int channels, width, height;
    color_map color_map;
} general_image;

general_image grayscale_to_rgb(general_image image);

#endif //BIO_CYPHER_TEST0_GENERAL_IMAGE_H
