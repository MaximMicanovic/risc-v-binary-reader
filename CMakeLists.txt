cmake_minimum_required(VERSION 3.10)
project(riscTest C)

set(CMAKE_C_STANDARD 99)

add_subdirectory(src/instructions)
add_subdirectory(src/cpu)
add_subdirectory(src/memory)

add_executable(riscTest tests.c)

target_link_libraries(riscTest PRIVATE instruction cpu memory)
