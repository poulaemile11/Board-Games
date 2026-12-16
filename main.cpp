
#include "BoardGame_Framework.h"
#include "Misere_Tic_Tac_Toe.h"
#include "XO_Game.h"
#include <iostream>
#include "Memory_Tic_Tac_Toe.h"
#include <limits>
#include <memory>
#include "5x5_Tic_Tac_Toe.h"
#include "Numerical_board.h"
#include "NumericalConsoleUI.h"
#include "Word_Tic_Tac_Toe.h"
#include "SUS.h"
#include "Diamond_Tic_Tac_Toe.h"
#include "Four_in_a_row.h"
#include "FourByFour.h"
#include "PyramidTicTacToe.h"
#include "infinity_XO.h"
#include "Obstacles_Tic_Tac_Toe.h"

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_game2() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_game1() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<Numerical_board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere_tic_tac_toe() {
    auto ui = std::make_shared<misere_tic_tac_toeConsoleUI>();
    auto board = std::make_shared<misere_tic_tac_toeBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_SUS_tic_tac_toe() {
    auto ui = std::make_shared<Sus_UI>();
    auto board = std::make_shared<Sus_board>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond_tic_tac() {
    auto ui = std::make_shared<diamond_tic_tacConsoleUI>();
    auto board = std::make_shared<diamond_tic_tacBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_5x5_tic_tac_toe() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word_tic_tac_toe() {
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Four_in_row() {
    auto ui = std::make_shared<FourinRow_UI>();
    auto board = std::make_shared<FourinRow_board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_by_four() {
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid_tictactoe() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity_xo() {
    auto ui = std::make_shared<Infinity_XOConsoleUI>();
    auto board = std::make_shared<Infinity_XOboard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_obstacles_tic_tac_toe() {
    auto ui = std::make_shared<obstacles_tic_tac_toe_ui>();
    auto board = std::make_shared<obstacles_tic_tac_toe_board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
                << "   FCAI Board Games Menu\n"
                << "==============================\n"
                << "1. Classic X-O (3x3)\n"
                << "2. Memory Tic-Tac-Toe (3x3)\n"
                << "3. Numerical XO\n"
                << "4. Misere_tic_tac_toe XO\n"
                << "5. SUS_tic_tac_toe \n"
                << "6. Diamond_tic_tac_toe \n"
                << "7. 5x5 Tic-Tac-Toe\n"
                << "8. Word Tic-Tac-Toe\n"
                << "9. Four-In-Row Tic-Tac-Toe\n"
                << "10. 4x4 Tic-Tac-Toe\n"
                << "11. Pyramid Tic-Tac-Toe\n"
                << "12. Infinity XO\n"
                << "13. Obstacles Tic-Tac-Toe\n"
                << "0. Exit\n"
                << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) {
            break;
        }

        switch (choice) {
            case 1:
                play_xo();
                break;
            case 2:
                play_game2();
                break;
            case 3:
                play_game1();
                break;
            case 4:
                play_misere_tic_tac_toe();
                break;
            case 5:
                play_SUS_tic_tac_toe();
                break;
            case 6:
                play_diamond_tic_tac();
                break;
            case 7:
                play_5x5_tic_tac_toe();
                break;
            case 8:
                play_word_tic_tac_toe();
                break;
            case 9:
                play_Four_in_row();
                break;
            case 10:
                play_four_by_four();
                break;
            case 11:
                play_pyramid_tictactoe();
                break;
            case 12:
                play_infinity_xo();
                break;
            case 13:
                play_obstacles_tic_tac_toe();
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
                break;
        }
    }
    return 0;
}
