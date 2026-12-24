cmake_minimum_required(VERSION 3.20)

project(aoc_day_08 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(CTest)

add_executable(day08 main.cpp)
target_compile_features(day08 PRIVATE cxx_std_23)
set_target_properties(day08 PROPERTIES CXX_EXTENSIONS OFF)

target_compile_options(day08 PRIVATE -Wall -Wextra -Wpedantic -Wshadow)
