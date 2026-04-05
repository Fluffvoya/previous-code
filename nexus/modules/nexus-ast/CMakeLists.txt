add_library(nexus-ast STATIC)

file(GLOB_RECURSE SOURCE_FILES
        *.cpp
)

target_sources(nexus-ast PRIVATE
        ${SOURCE_FILES}
)

target_include_directories(nexus-ast PUBLIC
        ../../
)
