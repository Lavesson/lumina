cmake_minimum_required(VERSION 3.26)
project(lumina)

set(CMAKE_C_STANDARD 17)

add_library(lumina STATIC
        src/lexer.h
        src/lexer.c
        src/parser.h
        src/parser.c
        src/debug.h
        src/debug.c
        src/io.h
        src/io.c
        src/ast.h
        src/ast.c
        src/typeinfo.h
        src/semantics.h
        src/semantics.c
        src/typemap.h
        src/typemap.c
        src/vm.h
        src/vm.c
        src/bytecode.h
        src/bytecode.c
        src/opcodes.h
)

add_executable(lumc src/lumc-main.c)
add_executable(lum src/lum-main.c)
target_link_libraries(lumc lumina)
target_link_libraries(lum lumina)
add_subdirectory(test)