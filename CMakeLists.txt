cmake_minimum_required(VERSION 3.16)

project(MiniFileManager)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(
    MiniFileManager

    src/main.cpp
    src/FileManager.cpp
    src/UI.cpp
)

target_link_libraries(
    MiniFileManager
    ncurses
)