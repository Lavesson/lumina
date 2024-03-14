cmake_minimum_required(VERSION 3.26)
project(lumina C)

set(CMAKE_C_STANDARD 17)

add_executable(lumina main.c
        scanner.h
        scanner.c
        parser.h
        parser.c
)
