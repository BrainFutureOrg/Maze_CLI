cmake_minimum_required(VERSION 4.0)
project(Maze_CLI C)

set(CMAKE_C_STANDARD 11)

add_executable(Maze_CLI
    src/main.c
    src/libraries/string_bfo/String_array_struct.c
    src/libraries/string_bfo/String_struct.c
    src/libraries/string_bfo/String_struct.h
    src/libraries/string_bfo/String_struct_formatting.c
    src/libraries/terminal_bfo/colors_bfo/bins.c
    src/libraries/terminal_bfo/colors_bfo/bins.h
    src/libraries/terminal_bfo/colors_bfo/colors.c
    src/libraries/terminal_bfo/colors_bfo/colors.h
    src/libraries/terminal_bfo/progress_bar/progres_bar.c
    src/libraries/terminal_bfo/progress_bar/progres_bar.h
    src/libraries/terminal_bfo/terminal_funcs.h
    src/image_IO/general_image.c
    src/image_IO/general_image.h
    src/image_IO/jpeg_IO.c
    src/image_IO/jpeg_IO.h
    src/image_IO/print_image.c
    src/image_IO/print_image.h )

target_link_libraries(Maze_CLI m)

find_package(JPEG REQUIRED)
include_directories(${JPEG_INCLUDE_DIR})
target_link_libraries(${PROJECT_NAME} ${JPEG_LIBRARY})

find_package(PNG REQUIRED)
include_directories(${PNG_INCLUDE_DIR})
target_link_libraries(${PROJECT_NAME} ${PNG_LIBRARY})
