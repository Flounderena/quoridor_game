cmake_minimum_required(VERSION 3.16)

project(maze_game CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(FLTK REQUIRED)

add_executable(maze_game utils.cpp algorithm.cpp
    main.cpp)

target_link_libraries(maze_game PRIVATE ${FLTK_LIBRARIES})