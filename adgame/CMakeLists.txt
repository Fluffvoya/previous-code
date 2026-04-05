cmake_minimum_required(VERSION 3.28)
project(adgame)

set(CMAKE_CXX_STANDARD 20)
# 主程序
add_executable(adgame)
## 头文件
target_include_directories(adgame PRIVATE
        ./
)
## 源文件
file(GLOB_RECURSE ADGAME_SOURCE_FILES
        src/*.cpp
)
target_sources(adgame
        PRIVATE
        ${ADGAME_SOURCE_FILES}
)

# 库导入
## glm
find_package(glm CONFIG REQUIRED)
target_link_libraries(adgame PRIVATE glm::glm-header-only)
## stb
target_include_directories(adgame PRIVATE
        thirdparty/stb/include
)
## glad
add_subdirectory(thirdparty/glad)
target_link_libraries(adgame PRIVATE
        glad
)
## SDL
find_package(SDL2 CONFIG REQUIRED)
target_link_libraries(adgame PRIVATE
        ${SDL2_LIBRARIES}
        SDL2::SDL2main
        SDL2::SDL2
)
## tbb
find_package(TBB CONFIG REQUIRED)
target_link_libraries(adgame PRIVATE
        TBB::tbb
        TBB::tbbmalloc
        TBB::tbbmalloc_proxy
)
## zstd
find_package(zstd CONFIG REQUIRED)
target_link_libraries(adgame PRIVATE zstd::libzstd)

find_package(box2d REQUIRED)
target_link_libraries(adgame PRIVATE box2d::box2d)

# 工具
## pkg
add_subdirectory(tool/pkg)