cmake_minimum_required(VERSION 3.16)

project(mediastat)

find_package(Boost CONFIG REQUIRED COMPONENTS Filesystem Json)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_subdirectory(./src)
