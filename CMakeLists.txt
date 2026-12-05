cmake_minimum_required(VERSION 4.5.0)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


project(chip8)

find_package(SDL3 REQUIRED)

add_executable(chip8 src/main.cpp src/instructions.cpp)

target_compile_options(chip8 PRIVATE -Wall -Wextra)

target_include_directories(chip8 PRIVATE include)
target_link_libraries(chip8 PRIVATE SDL3::SDL3)
