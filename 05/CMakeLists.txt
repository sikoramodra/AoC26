cmake_minimum_required(VERSION 3.20)

project(aoc_day_05 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(CTest)

add_executable(day05 main.cpp)
target_compile_features(day05 PRIVATE cxx_std_23)
set_target_properties(day05 PROPERTIES CXX_EXTENSIONS OFF)

target_compile_options(day05 PRIVATE -Wall -Wextra -Wpedantic -Wshadow)
