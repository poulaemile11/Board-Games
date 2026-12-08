
cmake_minimum_required(VERSION 3.20)

project(board_games LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(board_games
    main.cpp
    XO_Game.cpp
    Memory_Tic_Tac_Toe.cpp
    XO-Windows.cpp
)

target_include_directories(board_games PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)
