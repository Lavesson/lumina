add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/lib/googletest-1.14.0/)
include_directories(
        ${gtest_SOURCE_DIR}/include
        ${gtest_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/src)

add_executable(tests main.cpp
        lexer-tests.cpp
        parser-tests.cpp
        semantics-tests.cpp
        ast-comparisons.h
        ast-comparisons.cpp
        typemap-tests.cpp
)
target_link_libraries(tests gtest gtest_main lumina)