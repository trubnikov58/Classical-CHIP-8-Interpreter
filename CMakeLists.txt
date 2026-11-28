cmake_minimum_required(VERSION 3.25)
project(classical_chip8 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(chip8 src/main.c)

target_compile_options(chip8 PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)