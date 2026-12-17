#include "FourByFour.h"

#include <cstdlib>
#include <iostream>
#include <limits>


FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, EMPTY) {

    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';

    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) {
        return false;
    }

    int fromRow = move.get_origin()->first;
    int fromCol = move.get_origin()->second;
    int toRow = move.get_x();
    int toCol = move.get_y();
    char symbol = move.get_symbol();


    if (!in_bounds(fromRow, fromCol) || !in_bounds(toRow, toCol)) {
        return false;
    }


    if (board[fromRow][fromCol] != symbol) {
        return false;
    }


    if (board[toRow][toCol] != EMPTY) {
        return false;
    }


    int rowDifference = std::abs(toRow - fromRow);
    int colDifference = std::abs(toCol - fromCol);

    if (rowDifference + colDifference != 1) {
        return false;
    }

    board[toRow][toCol] = symbol;
    board[fromRow][fromCol] = EMPTY;
    ++n_moves;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();

    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            if (board[row][col] != symbol) {
                continue;
            }


            if (col <= 1 && board[row][col + 1] == symbol &&
                board[row][col + 2] == symbol) {
                return true;
            }


            if (row <= 1 && board[row + 1][col] == symbol &&
                board[row + 2][col] == symbol) {
                return true;
            }


            if (row <= 1 && col <= 1 &&
                board[row + 1][col + 1] == symbol &&
                board[row + 2][col + 2] == symbol) {
                return true;
            }


            if (row <= 1 && col >= 2 &&
                board[row + 1][col - 1] == symbol &&
                board[row + 2][col - 2] == symbol) {
                return true;
            }
        }
    }

    return false;
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            if (board[row][col] != symbol) {
                continue;
            }


            if (row > 0 && board[row - 1][col] == EMPTY) {
                moves.push_back(bgf::Move<char>(row - 1, col, symbol, row, col));
            }


            if (row < 3 && board[row + 1][col] == EMPTY) {
                moves.push_back(bgf::Move<char>(row + 1, col, symbol, row, col));
            }


            if (col > 0 && board[row][col - 1] == EMPTY) {
                moves.push_back(bgf::Move<char>(row, col - 1, symbol, row, col));
            }


            if (col < 3 && board[row][col + 1] == EMPTY) {
                moves.push_back(bgf::Move<char>(row, col + 1, symbol, row, col));
            }
        }
    }

    return moves;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    // After the current player moves, check whether the next player can move.
    char nextSymbol = (player.get_symbol() == 'X') ? 'O' : 'X';
    return get_valid_moves(nextSymbol).empty();
}



FourByFourConsoleUI::FourByFourConsoleUI() : bgf::ConsoleUI<char>(3) {
}

std::shared_ptr<bgf::Player<char>>
FourByFourConsoleUI::create_player(const std::string& name, char symbol) {
    int choice;

    std::cout << "Choose type for " << name << ":\n";
    std::cout << "1. Human\n";
    std::cout << "2. Random Computer\n";
    std::cout << "Choice: ";

    while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter 1 or 2: ";
    }

    if (choice == 2) {
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    }

    return std::make_shared<bgf::Player<char>>(
        name, symbol, bgf::PlayerType::HUMAN);
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourByFourConsoleUI::setup_players() {
    std::string firstName;
    std::string secondName;

    std::cout << "Enter name for Player X: ";
    std::getline(std::cin >> std::ws, firstName);

    std::cout << "Enter name for Player O: ";
    std::getline(std::cin >> std::ws, secondName);

    auto playerX = create_player(firstName, 'X');
    auto playerO = create_player(secondName, 'O');

    return {playerX, playerO};
}

std::optional<bgf::Move<char>>
FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int fromRow, fromCol, toRow, toCol;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")\n";
    std::cout << "Enter the row and column of the token you want to move,\n";
    std::cout << "then enter the destination row and column.\n";
    std::cout << "Example: 3 0 2 0\n";
    std::cout << "Move: ";

    while (!(std::cin >> fromRow >> fromCol >> toRow >> toCol) ||
           fromRow < 0 || fromRow > 3 || fromCol < 0 || fromCol > 3 ||
           toRow < 0 || toRow > 3 || toCol < 0 || toCol > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter four numbers from 0 to 3: ";
    }

    return bgf::Move<char>(toRow, toCol, player.get_symbol(), fromRow, fromCol);
}

