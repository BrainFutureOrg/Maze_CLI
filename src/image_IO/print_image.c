//
// Created by kosenko on 8/11/24.
//

#include "print_image.h"
#include "../libraries/terminal_bfo/colors_bfo/colors.h"
#include "general_image.h"
#include "../libraries/terminal_bfo/terminal_funcs.h"


#define upper_half_block "▀"

void print_jpeg_segment(general_image image, unsigned int row_start, unsigned int row_end, unsigned int col_start, unsigned int col_end){
    if(row_start > image.height){
        row_start = image.height;
    }
    if(row_end > image.height){
        row_end = image.height;
    }
    if(col_start > image.width){
        col_start = image.width;
    }
    if(col_end > image.width){
        col_end = image.width;
    }
    unsigned int image_surface = image.width*image.height;
    if(image.color_map==COLOR_MAP_RGB) {
        unsigned char *red_start = image.image, *green_start = image.image + image_surface, *blue_start =
                green_start + image_surface;
        unsigned int start_shift = image.width * row_start;
        red_start += start_shift;
        green_start += start_shift;
        blue_start += start_shift;
        for (; row_start < row_end; row_start++) {
            unsigned int col = col_start;
            unsigned int row_next = row_start;
            row_next++;//TODO try to do without this var
            unsigned char *red = red_start, *green = green_start, *blue = blue_start;
            if (row_next < row_end) {
                unsigned char *red_next = red_start + image.width, *green_next = green_start + image.width, *blue_next =
                        blue_start + image.width;
                for (; col < col_end; col++, red++, green++, blue++, red_next++, green_next++, blue_next++) {
                    COLOR fg = color_create_foreground_rgb(*red, *green, *blue);
                    COLOR bg = color_create_background_rgb(*red_next, *green_next, *blue_next);
                    printf("%s%s" upper_half_block, bg.line, fg.line);
                    free_color(fg);
                    free_color(bg);
                }
                row_start++;
                if (row_start + 1 < row_end) {
                    red_start += 2 * image.width;
                    green_start += 2 * image.width;
                    blue_start += 2 * image.width;
                }
            } else {
                for (; col < col_end; col++, red++, green++, blue++) {
                    COLOR fg = color_create_foreground_rgb(*red, *green, *blue);
                    printf("%s" upper_half_block, fg.line);
                    free_color(fg);
                }
            }
            color_to_default();
            //printf("end");
            putchar('\n');
        }
    }else if(image.color_map==COLOR_MAP_GRAYSCALE){
        unsigned char *img_start = image.image;
        unsigned int start_shift = image.width * row_start;
        img_start += start_shift;
        for (; row_start < row_end; row_start++) {
            unsigned int col = col_start;
            unsigned int row_next = row_start;
            row_next++;//TODO try to do without this var
            unsigned char *img_ptr = img_start;
            if (row_next < row_end) {
                unsigned char *img_ptr_next = img_ptr + image.width;
                for (; col < col_end; col++, img_ptr++, img_ptr_next++) {
                    COLOR fg = color_create_foreground_rgb(*img_ptr, *img_ptr, *img_ptr);
                    COLOR bg = color_create_background_rgb(*img_ptr_next, *img_ptr_next, *img_ptr_next);
                    printf("%s%s" upper_half_block, bg.line, fg.line);
                    free_color(fg);
                    free_color(bg);
                }
                row_start++;
                if (row_start + 1 < row_end) {
                    img_start += 2 * image.width;
                }
            } else {
                for (; col < col_end; col++, img_ptr++) {
                    COLOR fg = color_create_foreground_rgb(*img_ptr, *img_ptr, *img_ptr);
                    printf("%s" upper_half_block, fg.line);
                    free_color(fg);
                }
            }
            color_to_default();
            putchar('\n');
        }
    }
}

void print_jpeg_segment_to_file(FILE *file, general_image image, unsigned int row_start, unsigned int row_end, unsigned int col_start, unsigned int col_end){//TODO grayscale
    if(row_start > image.height){
        row_start = image.height;
    }
    if(row_end > image.height){
        row_end = image.height;
    }
    if(col_start > image.width){
        col_start = image.width;
    }
    if(col_end > image.width){
        col_end = image.width;
    }
    //TODO implement non-rgb color spaces
    unsigned int image_surface = image.width*image.height;
    unsigned char *red_start = image.image, *green_start = image.image + image_surface, *blue_start = green_start + image_surface;
    unsigned int start_shift = image.width*row_start;
    red_start+=start_shift;
    green_start+=start_shift;
    blue_start+=start_shift;
    for(; row_start<row_end; row_start++){
        unsigned int col = col_start;
        unsigned int row_next = row_start;
        row_next++;//TODO try to do without this var
        unsigned char *red = red_start, *green = green_start, *blue = blue_start;
        if(row_next<row_end){
            unsigned char *red_next = red_start+image.width, *green_next = green_start+image.width, *blue_next = blue_start+image.width;
            for(; col<col_end; col++, red++, green++, blue++, red_next++, green_next++, blue_next++){
                COLOR fg = color_create_foreground_rgb(*red, *green, *blue);
                COLOR bg = color_create_background_rgb(*red_next, *green_next, *blue_next);
                fprintf(file, "%s%s" upper_half_block, bg.line, fg.line);
                free_color(fg);
                free_color(bg);
            }
            row_start++;
            if(row_start+1<row_end){
                red_start+=2*image.width;
                green_start+=2*image.width;
                blue_start+=2*image.width;
            }
        }else{
            for(; col<col_end; col++, red++, green++, blue++){
                COLOR fg = color_create_foreground_rgb(*red, *green, *blue);
                fprintf(file, "%s" upper_half_block, fg.line);
                free_color(fg);
            }
        }
        COLOR default_color = create_color(DEFAULT);
        fprintf(file, "%s", default_color.line);
        free_color(default_color);
        putc('\n', file);
    }
}

void print_jpeg(general_image image){
    print_jpeg_segment(image, 0, image.height, 0, image.width);
}

void print_jpeg_to_file(FILE *file, general_image image){
    print_jpeg_segment_to_file(file, image, 0, image.height, 0, image.width);
}

void print_jpeg_segment_from_position(general_image image, unsigned int row_start, unsigned int row_end, unsigned int col_start, unsigned int col_end, unsigned int start_i, unsigned int start_j){
    if(row_start > image.height){
        row_start = image.height;
    }
    if(row_end > image.height){
        row_end = image.height;
    }
    if(col_start > image.width){
        col_start = image.width;
    }
    if(col_end > image.width){
        col_end = image.width;
    }
    unsigned int image_surface = image.width*image.height;
    if(image.color_map==COLOR_MAP_RGB) {
        unsigned char *red_start = image.image, *green_start = image.image + image_surface, *blue_start =
                green_start + image_surface;
        unsigned int start_shift = image.width * row_start;
        red_start += start_shift;
        green_start += start_shift;
        blue_start += start_shift;
        for (; row_start < row_end; row_start++) {
            terminal_goto_xy(start_j, start_i++);
            unsigned int col = col_start;
            unsigned int row_next = row_start;
            row_next++;//TODO try to do without this var
            unsigned char *red = red_start, *green = green_start, *blue = blue_start;
            if (row_next < row_end) {
                unsigned char *red_next = red_start + image.width, *green_next = green_start + image.width, *blue_next =
                        blue_start + image.width;
                for (; col < col_end; col++, red++, green++, blue++, red_next++, green_next++, blue_next++) {
                    COLOR fg = color_create_foreground_rgb(*red, *green, *blue);
                    COLOR bg = color_create_background_rgb(*red_next, *green_next, *blue_next);
                    printf("%s%s" upper_half_block, bg.line, fg.line);
                    free_color(fg);
                    free_color(bg);
                }
                row_start++;
                if (row_start + 1 < row_end) {
                    red_start += 2 * image.width;
                    green_start += 2 * image.width;
                    blue_start += 2 * image.width;
                }
            } else {
                for (; col < col_end; col++, red++, green++, blue++) {
                    COLOR fg = color_create_foreground_rgb(*red, *green, *blue);
                    printf("%s" upper_half_block, fg.line);
                    free_color(fg);
                }
            }
            color_to_default();
            //printf("end");
            //putchar('\n');
        }
    }else if(image.color_map==COLOR_MAP_GRAYSCALE){
        unsigned char *img_start = image.image;
        unsigned int start_shift = image.width * row_start;
        img_start += start_shift;
        for (; row_start < row_end; row_start++) {
            terminal_goto_xy(start_j, start_i++);
            unsigned int col = col_start;
            unsigned int row_next = row_start;
            row_next++;//TODO try to do without this var
            unsigned char *img_ptr = img_start;
            if (row_next < row_end) {
                unsigned char *img_ptr_next = img_ptr + image.width;
                for (; col < col_end; col++, img_ptr++, img_ptr_next++) {
                    COLOR fg = color_create_foreground_rgb(*img_ptr, *img_ptr, *img_ptr);
                    COLOR bg = color_create_background_rgb(*img_ptr_next, *img_ptr_next, *img_ptr_next);
                    printf("%s%s" upper_half_block, bg.line, fg.line);
                    free_color(fg);
                    free_color(bg);
                }
                row_start++;
                if (row_start + 1 < row_end) {
                    img_start += 2 * image.width;
                }
            } else {
                for (; col < col_end; col++, img_ptr++) {
                    COLOR fg = color_create_foreground_rgb(*img_ptr, *img_ptr, *img_ptr);
                    printf("%s" upper_half_block, fg.line);
                    free_color(fg);
                }
            }
            color_to_default();
            //putchar('\n');
        }
    }   
}

void print_jpeg_from_position(general_image image, unsigned int start_i, unsigned int start_j){
    print_jpeg_segment_from_position(image, 0, image.height, 0, image.width, start_i, start_j);
}
