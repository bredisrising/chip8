cmake_minimum_required(VERSION 4.5.0)
project(chip8)

find_package(SDL3 REQUIRED)

add_executable(chip8 src/main.cpp src/instructions.cpp)
target_include_directories(chip8 PRIVATE include)
target_link_libraries(chip8 PRIVATE SDL3::SDL3)
