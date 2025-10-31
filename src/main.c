#include "image_IO/general_image.h"
#include<stdio.h>
#include <termios.h>
#include<png.h>
#include <pngconf.h>
#include <stdlib.h>
#include <string.h>
#ifndef uint
#define uint unsigned int
#endif
#include "libraries/terminal_bfo/colors_bfo/colors.h"
#include "libraries/terminal_bfo/terminal_funcs.h"
#include <sys/ioctl.h>
#include <unistd.h>
#include "image_IO/general_image.h"
#include "image_IO/jpeg_IO.h"
#include "image_IO/print_image.h"
#include <time.h>

/*struct png_simple{
    png_bytepp img;
    png_uint_32 width, height;
};

struct png_simple read_png(char *path){
    FILE *f = fopen(path, "rb");
    png_structp png_ptr = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
    png_infop info_ptr = png_create_info_struct(png_ptr);
    png_init_io(png_ptr, f);
    png_read_png(png_ptr, info_ptr, PNG_TRANSFORM_IDENTITY, NULL);
    png_bytepp row_pointers = png_get_rows(png_ptr, info_ptr);
    struct png_simple result;
    result.img = row_pointers;
    printf("%d\n", result.img[59][400]);
    result.height = png_get_image_height(png_ptr, info_ptr);
    result.width = png_get_image_width(png_ptr, info_ptr);
    png_destroy_read_struct(&png_ptr, &info_ptr, NULL);
    fclose(f);
    return result;
}
*/

/* msleep(): Sleep for the requested number of milliseconds. */
int msleep(long msec)
{
    struct timespec ts;
    int res;

    if (msec < 0)
    {
        errno = EINVAL;
        return -1;
    }

    ts.tv_sec = msec / 1000;
    ts.tv_nsec = (msec % 1000) * 1000000;

    do
    {
        res = nanosleep(&ts, &ts);
    }
    while (res && errno == EINTR);

    return res;
}

struct level{
    char *map;
    int start_x,start_y,x,y;
    char finish, surprize;
};

int MAP_WIDTH=100, MAP_HEIGHT=60;
char BG='0', WALL='1', END='2', PLAYER='3', SURPRISE='4';

struct level level_from_file(char * path){
    FILE *f = fopen(path, "r");
    struct level result;
    result.map = malloc(MAP_WIDTH*MAP_HEIGHT);
    char buffer[MAP_WIDTH+2];
    for(int i=0; i<MAP_HEIGHT; i++){
        fgets(buffer, MAP_WIDTH+2, f);
        memcpy(result.map+MAP_WIDTH*i, buffer, MAP_WIDTH);
        for(int j=0; j<MAP_WIDTH; j++){
            if(result.map[MAP_WIDTH*i+j]==PLAYER){
                result.start_x = result.x =j;
                result.start_y = result.y =i;
                //result.map[MAP_WIDTH*i+j] = BG;
            }
        }
    }
    fclose(f);
    result.finish = 0;
    result.surprize = 0;
    return result;
}

void fill_bg(struct winsize size)
{        
    terminal_goto_xy(0, 0);
    color_to_rgb_background(0,0,0);
    for (int i = 0; i < size.ws_row; i++)
    {
        for (int j = 0; j < size.ws_col; j++)
        {
            printf(" ");
        }
    }
}

struct rgb{unsigned char rgb[3];};

struct rgb color_from_level(char map_element){
    struct rgb result;
    if(map_element == BG || map_element == SURPRISE){
        result.rgb[0]=0;
        result.rgb[1]=255;
        result.rgb[2]=255;
    }if(map_element == WALL){
        result.rgb[0]=0;
        result.rgb[1]=0;
        result.rgb[2]=0;
    }if(map_element == END){
        result.rgb[0]=255;
        result.rgb[1]=0;
        result.rgb[2]=0;
    }if(map_element == PLAYER){
        result.rgb[0]=0;
        result.rgb[1]=0;
        result.rgb[2]=255;
    }
    return result;
}

void move_player(struct level *lvl){
    char move = getchar();
    lvl->map[lvl->y*MAP_WIDTH+lvl->x] = BG;
    if(move == 'w'){
        lvl->y--;
        if(lvl->y<0){
            lvl->x = lvl->start_x;
            lvl->y = lvl->start_y;
        }
    }else if(move == 'a'){
        lvl->x--;
        if(lvl->x<0){
            lvl->x = lvl->start_x;
            lvl->y = lvl->start_y;
        }
    }else if(move == 's'){
        lvl->y++;
        if(lvl->y>=MAP_HEIGHT){
            lvl->x = lvl->start_x;
            lvl->y = lvl->start_y;
        }
    }else if(move == 'd'){
        lvl->x++;
        if(lvl->x>=MAP_WIDTH){
            lvl->x = lvl->start_x;
            lvl->y = lvl->start_y;
        }
    }
    if(lvl->map[lvl->y*MAP_WIDTH+lvl->x] == WALL){
        lvl->x = lvl->start_x;
        lvl->y = lvl->start_y;
    }else if(lvl->map[lvl->y*MAP_WIDTH+lvl->x] == END){
        lvl->finish = 1;
    }else if(lvl->map[lvl->y*MAP_WIDTH+lvl->x] == SURPRISE){
        lvl->surprize = 1;
    }
    lvl->map[lvl->y*MAP_WIDTH+lvl->x] = PLAYER;
}

void print_level(struct level to_print){
    struct winsize size;
    ioctl(STDIN_FILENO, TIOCGWINSZ, &size);fill_bg(size);
    int start_i = (size.ws_row - MAP_HEIGHT/2)/2;
    int start_j = (size.ws_col - MAP_WIDTH) / 2;
    for(int i=0; i<MAP_HEIGHT/2; i++){
        terminal_goto_xy(start_j, start_i++);
        for(int j=0; j<MAP_WIDTH; j++){
            struct rgb color_1 = color_from_level(to_print.map[i*2*MAP_WIDTH+j]);
            struct rgb color_2 = color_from_level(to_print.map[(i*2+1)*MAP_WIDTH+j]);
            color_to_rgb_foreground(color_1.rgb[0],color_1.rgb[1],color_1.rgb[2]);
            color_to_rgb_background(color_2.rgb[0],color_2.rgb[1],color_2.rgb[2]);
            printf("▀");
        }
    }
}

void print_surprize(general_image img){
    struct winsize size;
    fill_bg(size);
    ioctl(STDIN_FILENO, TIOCGWINSZ, &size);fill_bg(size);
    int start_i = (size.ws_row - img.height/2)/2;
    int start_j = (size.ws_col - img.width) / 2;
    print_jpeg_from_position(img, start_i, start_j);
}

int main(){
    int lvl_n = 1;
    struct level lvl = level_from_file("../levels/1.txt");
    struct termios old_settings, new_settings;
    tcgetattr(STDIN_FILENO, &old_settings);
    new_settings = old_settings;
    new_settings.c_lflag &= ~(ICANON | ECHO | ISIG);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
    print_level(lvl);
    while(1){
        move_player(&lvl);
        print_level(lvl);
        fflush(stdout);
        if(lvl.finish){
            if (lvl_n==1){
                lvl = level_from_file("../levels/2.txt");
            }else if(lvl_n==2){
                lvl = level_from_file("../levels/3.txt");
            }else
            {
                break;
            }
            lvl_n++;
        }
        if(lvl.surprize){
            break;
        }
    }
    if(lvl.surprize){
        jpeg_image img_jpg = read_jpeg("../levels/surprize.jpg");
        //print_level(lvl);
        general_image img = jpeg_to_general(img_jpg);
        print_surprize(img);
        fflush(stdout);
        msleep(4000);
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &old_settings);
    return 0;
}
