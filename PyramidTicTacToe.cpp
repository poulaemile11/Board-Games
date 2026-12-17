#include "PyramidTicTacToe.h"

#include <iostream>
#include <limits>

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, EMPTY) {
}

bool PyramidBoard::is_valid_cell(int row, int col) const {
    if (!in_bounds(row, col)) {
        return false;
    }

    if (row == 0) {
        return col == 2;
    }

    if (row == 1) {
        return col >= 1 && col <= 3;
    }

    return row == 2;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int row = move.get_x();
    int col = move.get_y();

    if (move.has_origin() || !is_valid_cell(row, col) ||
        board[row][col] != EMPTY) {
        return false;
    }

    board[row][col] = move.get_symbol();
    ++n_moves;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();

    if (board[1][1] == symbol &&
        board[1][2] == symbol &&
        board[1][3] == symbol) {
        return true;
    }

    for (int col = 0; col < 3; ++col) {
        if (board[2][col] == symbol &&
            board[2][col + 1] == symbol &&
            board[2][col + 2] == symbol) {
            return true;
        }
    }

    const int lines[3][3][2] = {
        {{0, 2}, {1, 2}, {2, 2}},
        {{0, 2}, {1, 1}, {2, 0}},
        {{0, 2}, {1, 3}, {2, 4}}
    };

    for (const auto& line : lines) {
        if (board[line[0][0]][line[0][1]] == symbol &&
            board[line[1][0]][line[1][1]] == symbol &&
            board[line[2][0]][line[2][1]] == symbol) {
            return true;
        }
    }

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;

    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 5; ++col) {
            if (is_valid_cell(row, col) && board[row][col] == EMPTY) {
                return false;
            }
        }
    }

    return true;
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 5; ++col) {
            if (is_valid_cell(row, col) && board[row][col] == EMPTY) {
                moves.emplace_back(row, col, symbol);
            }
        }
    }

    return moves;
}

PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(3) {
}

void PyramidConsoleUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix) const {

    if (matrix.size() != 3 || matrix[0].size() != 5) {
        return;
    }

    std::cout << "\n";
    std::cout << "              " << matrix[0][2] << '\n';
    std::cout << "           " << matrix[1][1] << "   "
              << matrix[1][2] << "   " << matrix[1][3] << '\n';
    std::cout << "        " << matrix[2][0] << "   "
              << matrix[2][1] << "   " << matrix[2][2] << "   "
              << matrix[2][3] << "   " << matrix[2][4] << "\n\n";

    std::cout << "Top: (0,2)\n";
    std::cout << "Middle: (1,1), (1,2), (1,3)\n";
    std::cout << "Bottom: (2,0), (2,1), (2,2), (2,3), (2,4)\n";
}

std::shared_ptr<bgf::Player<char>> PyramidConsoleUI::create_player(
    const std::string& name, char symbol) {

    int choice;

    std::cout << "Choose type for " << name << ":\n"
              << "1. Human\n"
              << "2. Random Computer\n"
              << "Choice: ";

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
PyramidConsoleUI::setup_players() {
    std::string firstName;
    std::string secondName;

    std::cout << "Enter name for Player X: ";
    std::getline(std::cin >> std::ws, firstName);

    std::cout << "Enter name for Player O: ";
    std::getline(std::cin >> std::ws, secondName);

    return {
        create_player(firstName, 'X'),
        create_player(secondName, 'O')
    };
}

std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(
    const bgf::Player<char>& player) {

    int row, col;

    std::cout << "\n" << player.get_name() << " ("
              << player.get_symbol() << "), enter row and column: ";

    while (!(std::cin >> row >> col) ||
           row < 0 || row > 2 || col < 0 || col > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid coordinates. Enter row and column: ";
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}
