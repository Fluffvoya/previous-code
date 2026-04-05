cmake_minimum_required(VERSION 3.28)
project(pkg)
set(CMAKE_CXX_STANDARD 20)

add_executable(pkg)
target_sources(pkg PRIVATE
        main.cpp
        pack.cpp
)

find_package(zstd CONFIG REQUIRED)
target_link_libraries(pkg PRIVATE zstd::libzstd)
target_include_directories(pkg PRIVATE
        ../../thirdparty/stb/include
)