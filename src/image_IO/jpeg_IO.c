//
// Created by kosenko on 8/10/24.
//

#include "jpeg_IO.h"

#include <stdlib.h>

jpeg_image read_jpeg(char *filename)
{
    struct jpeg_decompress_struct cinfo;
    struct jpeg_error_mgr error_mgr;
    FILE *infile;
    JSAMPARRAY buffer;

    int row_stride;
    if ((infile = fopen(filename, "rb")) == NULL)
    {
        printf("Can't open file %s", filename);
        jpeg_image result = {0, 0, 0, 0};
        return result;
    }

    cinfo.err = jpeg_std_error(&error_mgr);
    jpeg_create_decompress(&cinfo);
    jpeg_stdio_src(&cinfo, infile);
    jpeg_read_header(&cinfo, TRUE);
    jpeg_start_decompress(&cinfo);
    row_stride = cinfo.output_width * cinfo.output_components;
    buffer = (*cinfo.mem->alloc_sarray)((j_common_ptr)&cinfo, JPOOL_IMAGE, row_stride, 1);

    jpeg_image result = {malloc(cinfo.output_components * cinfo.output_width * cinfo.output_height * sizeof(JSAMPLE)),
                         cinfo.output_components, cinfo.output_width, cinfo.output_height};
    int row_num = 0;
    while (cinfo.output_scanline < cinfo.output_height)
    {
        jpeg_read_scanlines(&cinfo, buffer, 1);
        JSAMPROW pixel = *buffer;
        for (int col = 0; col < cinfo.output_width; /*pixel++,*/ col++)
        {
            for (int channel = 0; channel < cinfo.output_components; channel++, pixel++)
            {
                result.image[result.width * (result.height * channel + row_num) + col] =
                    *pixel; //TODO optimize index calculation
            }
        }
        row_num++;
    }

    jpeg_finish_decompress(&cinfo);
    jpeg_destroy_decompress(&cinfo);
    fclose(infile);

    return result;
}

jpeg_image jpeg_process_rows(char *filename, row_callback callback, void *additional_callback_data)
{
    struct jpeg_decompress_struct cinfo;
    struct jpeg_error_mgr error_mgr;
    FILE *infile;
    JSAMPARRAY buffer;

    int row_stride;
    if ((infile = fopen(filename, "rb")) == NULL)
    {
        printf("Can't open file %s", filename);
        jpeg_image result = {0, 0, 0, 0};
        return result;
    }

    cinfo.err = jpeg_std_error(&error_mgr);
    jpeg_create_decompress(&cinfo);
    jpeg_stdio_src(&cinfo, infile);
    jpeg_read_header(&cinfo, TRUE);
    jpeg_start_decompress(&cinfo);
    row_stride = cinfo.output_width * cinfo.output_components;
    buffer = (*cinfo.mem->alloc_sarray)((j_common_ptr)&cinfo, JPOOL_IMAGE, row_stride, 1);

    jpeg_image result = {malloc(cinfo.output_components * cinfo.output_width * cinfo.output_height * sizeof(JSAMPLE)),
                         cinfo.output_components, cinfo.output_width, cinfo.output_height};
    while (cinfo.output_scanline < cinfo.output_height)
    {
        jpeg_read_scanlines(&cinfo, buffer, 1);
        callback(buffer, additional_callback_data);
    }

    jpeg_finish_decompress(&cinfo);
    jpeg_destroy_decompress(&cinfo);
    fclose(infile);

    return result;
}

void write_jpeg(char *filename, jpeg_image image, unsigned char quality, J_COLOR_SPACE color_space)
{
    struct jpeg_compress_struct cinfo;
    struct jpeg_error_mgr err_mgr;
    FILE *outfile;

    cinfo.err = jpeg_std_error(&err_mgr);
    jpeg_create_compress(&cinfo);

    if ((outfile = fopen(filename, "wb")) == NULL)
    {
        printf("Can't open file %s", filename);
        return;
    }
    jpeg_stdio_dest(&cinfo, outfile);

    cinfo.image_width = image.width;
    cinfo.image_height = image.height;
    cinfo.input_components = image.channels;
    cinfo.in_color_space = color_space;
    jpeg_set_defaults(&cinfo);
    jpeg_set_quality(&cinfo, quality, TRUE);

    jpeg_start_compress(&cinfo, TRUE);
    unsigned int row_stride = image.width * image.channels;
    JSAMPLE buffer[row_stride], *buffer_ptr, *channel_ptrs[image.channels];
    channel_ptrs[0] = image.image;
    for (int i = 1; i < image.channels; i++)
    {
        channel_ptrs[i] = channel_ptrs[i - 1] + image.width * image.height;
    }
    while (cinfo.next_scanline < cinfo.image_height)
    {
        buffer_ptr = buffer;
        for (int i = 0; i < image.width; i++)
        {
            for (int j = 0; j < image.channels; j++, buffer_ptr++)
            {
                *buffer_ptr = *(channel_ptrs[j]);
                channel_ptrs[j]++;
            }
        }
        JSAMPLE *buffer_as_ptr = buffer;
        jpeg_write_scanlines(&cinfo, &buffer_as_ptr, 1);
    }

    jpeg_finish_compress(&cinfo);
    fclose(outfile);

    jpeg_destroy_compress(&cinfo);
}

inline void free_jpeg_image(jpeg_image to_free)
{
    free(to_free.image);
}

general_image jpeg_to_general(jpeg_image image)
{
    general_image
        result = {image.image, image.channels, image.width, image.height, COLOR_MAP_RGB};//TODO adapt to grayscale also
    return result;
}