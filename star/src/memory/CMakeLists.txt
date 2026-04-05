cmake_minimum_required(VERSION 3.26)
project(memory)

add_library(memory STATIC)

file(GLOB_RECURSE STAR_MEMORY_SOURCE_FILES
        *.cpp
)
target_sources(memory
        PRIVATE
        ${STAR_MEMORY_SOURCE_FILES}
)
target_include_directories(memory
        PUBLIC
        include
)