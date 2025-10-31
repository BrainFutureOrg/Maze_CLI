//
// Created by kosenko on 8/10/24.
//

#ifndef JPEG_IO_H
#define JPEG_IO_H
#include <stdio.h>
#include <jpeglib.h>
#include <setjmp.h>
#include "general_image.h"

// struct to contain image data
typedef struct {
    JSAMPLE *image; //indexes: channel, row, column
    unsigned int channels, width, height; //dimensions
}jpeg_image;

// function signature that can be used as argument in row-by-row processing functions
typedef void (*row_callback)(JSAMPARRAY row, void *additional_data);

// reads image from filename
jpeg_image read_jpeg(char *filename);

// reads image row-by-row, sends rows to callback along with additional callback data
jpeg_image jpeg_process_rows(char *filename, row_callback callback, void *additional_callback_data);

// writes image to file specified by filename with specified quality in range 0-100 and specified color_space
void write_jpeg(char *filename, jpeg_image image, unsigned char quality, J_COLOR_SPACE color_space);

// frees anything that needs freeing from jpeg_image
inline void free_jpeg_image(jpeg_image to_free);

// converts jpeg_image structure to general_image, copying is shallow
general_image jpeg_to_general(jpeg_image image);

#endif //JPEG_IO_H
