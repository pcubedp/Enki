cmake_minimum_required(VERSION 3.16)

project(Enki LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable (enki
    src/main.cpp
    src/lexer.cpp
    src/parser.cpp
    src/grid_builder.cpp
)

target_include_directories(enki PRIVATE include)