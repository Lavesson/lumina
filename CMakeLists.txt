cmake_minimum_required(VERSION 3.26)
project(lumina C)

set(CMAKE_C_STANDARD 17)

add_executable(lumina main.c
        lexer.h
        lexer.c
        parser.h
        parser.c
        debug.h
        debug.c
)
