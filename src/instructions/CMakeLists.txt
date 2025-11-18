add_library(instruction instruction.c)
target_include_directories(instruction PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(instruction PUBLIC cpu memory)
