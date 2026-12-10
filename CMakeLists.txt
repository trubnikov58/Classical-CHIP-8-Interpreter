cmake_minimum_required(VERSION 3.25)
project(classical_chip8 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL2 REQUIRED)
add_executable(chip8 src/main.c src/chip8.c src/platform_sdl.c)

target_link_libraries(chip8 PRIVATE SDL2::SDL2)
target_include_directories(chip8 PRIVATE include)
target_compile_definitions(chip8 PRIVATE SDL_MAIN_HANDLED)
target_compile_options(chip8 PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)