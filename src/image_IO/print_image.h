//
// Created by kosenko on 8/11/24.
//

#ifndef BIO_CYPHER_TEST0_PRINT_IMAGE_H
#define BIO_CYPHER_TEST0_PRINT_IMAGE_H

#include <stdio.h>
#include "general_image.h"

// prints part of jpeg_image. Starting indexes are included, ending are not. Indexes start with 0
void print_jpeg_segment(general_image image, unsigned int row_start, unsigned int row_end, unsigned int col_start, unsigned int col_end);

// prints part of jpeg_image to file. Starting indexes are included, ending are not. Indexes start with 0
void print_jpeg_segment_to_file(FILE *file, general_image image, unsigned int row_start, unsigned int row_end, unsigned int col_start, unsigned int col_end);

void print_jpeg(general_image image);

void print_jpeg_to_file(FILE *file, general_image image);

void print_jpeg_segment_from_position(general_image image, unsigned int row_start, unsigned int row_end, unsigned int col_start, unsigned int col_end, unsigned int start_i, unsigned int start_j);

void print_jpeg_from_position(general_image image, unsigned int start_i, unsigned int start_j);
#endif //BIO_CYPHER_TEST0_PRINT_IMAGE_H
