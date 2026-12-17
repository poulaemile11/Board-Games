#include "Four_In_A_Row.h"
#include <iostream>
#include <limits>

FourinRow_board::FourinRow_board()
    : bgf::Board<char>(6, 7, BLANK) {}

bool FourinRow_board::has_four_in_row(char sym) const {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == sym &&
                board[r][c + 1] == sym &&
                board[r][c + 2] == sym &&
                board[r][c + 3] == sym) {
                return true;
            }
        }
    }

    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == sym &&
                board[r + 1][c] == sym &&
                board[r + 2][c] == sym &&
                board[r + 3][c] == sym) {
                return true;
            }
        }
    }

    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == sym &&
                board[r + 1][c + 1] == sym &&
                board[r + 2][c + 2] == sym &&
                board[r + 3][c + 3] == sym) {
                return true;
            }
        }
    }

    for (int r = 3; r < rows; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == sym &&
                board[r - 1][c + 1] == sym &&
                board[r - 2][c + 2] == sym &&
                board[r - 3][c + 3] == sym) {
                return true;
            }
        }
    }

    return false;
}

bool FourinRow_board::update_board(const bgf::Move<char>& move) {
    int c = move.get_y();
    char sym = move.get_symbol();

    if (c < 0 || c >= columns) {
        return false;
    }
    if (sym != 'X' && sym != 'O') {
        return false;
    }

    for (int r = rows - 1; r >= 0; --r) {
        if (board[r][c] == BLANK) {
            board[r][c] = sym;
            ++n_moves;
            return true;
        }
    }

    return false;
}

bool FourinRow_board::is_win(const bgf::Player<char>& player) const {
    return has_four_in_row(player.get_symbol());
}

bool FourinRow_board::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return (n_moves == rows * columns) && !has_four_in_row('X') && !has_four_in_row('O');
}

std::vector<bgf::Move<char>> FourinRow_board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int c = 0; c < columns; ++c) {
        for (int r = rows - 1; r >= 0; --r) {
            if (board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
                break;
            }
        }
    }
    return moves;
}

FourinRow_UI::FourinRow_UI(int r, int col)
    : bgf::ConsoleUI<char>(col), row(r) {}

std::optional<bgf::Move<char>> FourinRow_UI::get_human_move(const bgf::Player<char>& player) {
    std::cout << "please choose index of column from 0 to " << (7 - 1) << std::endl;
    int c = 0;
    if (!(std::cin >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(0, c, player.get_symbol());
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourinRow_UI::setup_players() {
    std::string name1 = prompt_player_name("Player 1");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    std::string name2 = prompt_player_name("Player 2");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    std::shared_ptr<bgf::Player<char>> p1 =
        (type1 == bgf::PlayerType::RANDOM)
            ? std::make_shared<bgf::RandomPlayer<char>>(name1, 'X')
            : std::make_shared<bgf::Player<char>>(name1, 'X', type1);

    std::shared_ptr<bgf::Player<char>> p2 =
        (type2 == bgf::PlayerType::RANDOM)
            ? std::make_shared<bgf::RandomPlayer<char>>(name2, 'O')
            : std::make_shared<bgf::Player<char>>(name2, 'O', type2);

    return {p1, p2};
}