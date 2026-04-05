cmake_minimum_required(VERSION 3.26)
project(log)

add_library(log STATIC)

file(GLOB_RECURSE STAR_LOG_SOURCE_FILES
        *.cpp
)
target_sources(log
        PRIVATE
        ${STAR_LOG_SOURCE_FILES}
)
target_include_directories(log
        PUBLIC
        include
)
target_link_libraries(log
        PUBLIC
        mod
        def
)