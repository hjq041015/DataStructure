cmake_minimum_required(VERSION 3.30)
project(test C)

set(CMAKE_C_STANDARD 99)

add_library(test STATIC library.c
        main.c)
