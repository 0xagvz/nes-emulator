cmake_minimum_required(VERSION 3.16)
project(nes_emulator)

set(CMAKE_CXX_STANDARD 17)

file(GLOB SOURCES CONFIGURE_DEPENDS "src/*.cpp")

find_package(SDL2 REQUIRED)

add_executable(nes_emulator ${SOURCES})

target_include_directories(nes_emulator PRIVATE src ${SDL2_INCLUDE_DIRS})
target_link_libraries(nes_emulator PRIVATE ${SDL2_LIBRARIES})
