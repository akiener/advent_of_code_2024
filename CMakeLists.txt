cmake_minimum_required(VERSION 4.0)
project(advent_of_code_2024)

set(CMAKE_CXX_STANDARD 20)

add_executable(advent_of_code_2024 main.cpp
        src/util.h
        vendor/flux.hpp
        src/day01.cpp
        src/day01.h
        src/day02.cpp
        src/day02.h)
