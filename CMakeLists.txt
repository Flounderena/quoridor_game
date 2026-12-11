cmake_minimum_required(VERSION 3.16)

project(maze_game CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(FLTK REQUIRED)

add_executable(maze_game
    app.cpp
    algorithm.cpp
    board.cpp
    cell.cpp
    grid.cpp
    player.cpp
    main.cpp
)

target_link_libraries(maze_game PRIVATE ${FLTK_LIBRARIES})


add_executable(maze_game_tests
    algorithm.cpp
    cell.cpp
    grid.cpp
    player.cpp
    test.cpp
)

enable_testing()
add_test(NAME corridor_tests COMMAND maze_game_tests)