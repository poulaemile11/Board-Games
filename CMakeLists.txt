
cmake_minimum_required(VERSION 3.20)

project(board_games LANGUAGES CXX)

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
        Numerical_board.h
        Misere_Tic_Tac_Toe.cpp
        Misere_Tic_Tac_Toe.h
        SUS.h
        SUS.cpp
        Diamond_Tic_Tac_Toe.cpp
        Diamond_Tic_Tac_Toe.h
        5x5_Tic_Tac_Toe.cpp
        5x5_Tic_Tac_Toe.h
        Obstacles_Tic_Tac_Toe.cpp
        Obstacles_Tic_Tac_Toe.h
        Word_Tic_Tac_Toe.cpp
        Word_Tic_Tac_Toe.h
        Four_in_a_row.h
        Four_in_a_row.cpp
        FourByFour.cpp
        FourByFour.h
        PyramidTicTacToe.cpp
        PyramidTicTacToe.h
        infinity_XO.cpp
        infinity_XO.h
        
)

