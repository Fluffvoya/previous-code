add_executable(nexus-ast-test)
target_sources(nexus-ast-test PRIVATE
        test.cpp
)
target_link_libraries(nexus-ast-test PRIVATE
        nexus-ast
)