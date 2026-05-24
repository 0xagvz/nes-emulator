cmake_minimum_required(VERSION 3.16)
project(nes_emulator)

set(CMAKE_CXX_STANDARD 17)

file(GLOB SOURCES "src/*.cpp")

add_executable(nes_emulator ${SOURCES})

target_include_directories(nes_emulator PRIVATE src)
