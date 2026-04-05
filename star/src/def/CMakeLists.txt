cmake_minimum_required(VERSION 3.26)
project(def)

add_library(def STATIC)

file(GLOB_RECURSE STAR_DEF_SOURCE_FILES
        *.cpp
)

target_sources(def
        PRIVATE
        ${STAR_DEF_SOURCE_FILES}
)
target_include_directories(def
        PUBLIC
        include
)
target_link_libraries(def
        PUBLIC
        mod
)
