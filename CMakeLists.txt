cmake_minimum_required(VERSION 3.16)

project(maze_game CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(FLTK REQUIRED)

add_executable(maze_game
    frontend/app.cpp
    frontend/board.cpp

    backend/algorithm.cpp
    backend/cell.cpp
    backend/grid.cpp
    backend/player.cpp

    main.cpp
)

target_link_libraries(maze_game PRIVATE ${FLTK_LIBRARIES})


add_executable(maze_game_tests
    backend/algorithm.cpp
    backend/cell.cpp
    backend/grid.cpp
    backend/player.cpp
    
    test.cpp
)

enable_testing()
add_test(NAME corridor_tests COMMAND maze_game_tests)