cmake_minimum_required(VERSION 4.2.2)
project(Npp LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/../bin)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(Compiler)
add_subdirectory(Interpreter)
add_subdirectory(Disassembler)
add_subdirectory(Compiler/Tests)
