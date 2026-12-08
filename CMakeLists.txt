
cmake_minimum_required(VERSION 3.20)

project(board_games LANGUAGES CXX)

<<<<<<< HEAD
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
=======
set(CMAKE_CXX_STANDARD 20)

include_directories(.)

add_executable(board_games
        BoardGame_Framework.h
        main.cpp
        XO-Windows.cpp
        XO_Game.cpp
        XO_Game.h
        Memory_Tic_Tac_Toe.cpp
        Memory_Tic_Tac_Toe.h
        NumericalConsoleUI.cpp
        NumericalConsoleUI.h
        Numerical_board.cpp
        Numerical_board.h)
>>>>>>> 405f7c3135b761bd8be35750ff09dc1bb0477497
