cmake_minimum_required(VERSION 3.26)
project(mod)

add_library(mod STATIC)

file(GLOB_RECURSE STAR_MOD_SOURCE_FILES
        *.cpp
)
target_sources(mod
        PRIVATE
        ${STAR_MOD_SOURCE_FILES}
)
target_include_directories(mod
        PUBLIC
        include
)
