cmake_minimum_required(VERSION 3.20)

project(aoc_day_07 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(CTest)

add_executable(day07 main.cpp)
target_compile_features(day07 PRIVATE cxx_std_23)
set_target_properties(day07 PROPERTIES CXX_EXTENSIONS OFF)

target_compile_options(day07 PRIVATE -Wall -Wextra -Wpedantic -Wshadow)
