cmake_minimum_required(VERSION 3.12)
project(Program1_Search CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Release)

add_executable(program1
    src/main.cpp
    src/graph.cpp
    src/bfs.cpp
    src/dfs.cpp
    src/iddfs.cpp
    src/bestfs.cpp
    src/astar.cpp
)

target_include_directories(program1 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
