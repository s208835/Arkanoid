cmake_minimum_required(VERSION 3.16)
project(Arkanoid LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

add_executable(Arkanoid
    src/main.cpp
    src/Game.cpp
    src/Menu.cpp
    src/GameState.cpp
)

target_link_libraries(Arkanoid PRIVATE SFML::Graphics SFML::Window SFML::System)

if (MSVC)
    target_compile_options(Arkanoid PRIVATE /W4)
else()
    target_compile_options(Arkanoid PRIVATE -Wall -Wextra)
endif()
