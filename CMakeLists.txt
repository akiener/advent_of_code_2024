cmake_minimum_required(VERSION 4.0)
project(advent_of_code_2024)

set(CMAKE_CXX_STANDARD 20)

add_executable(advent_of_code_2024 main.cpp
        util.h
        lib/flux.hpp)
