#include "Infinity_XO.h"

Infinity_XOboard::Infinity_XOboard()
    : bgf::Board<char>(3, 3, BLANK) {}

bool Infinity_XOboard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (r < 0 || r >= rows || c < 0 || c >= columns) {
        return false;
    }
    if (sym != 'X' && sym != 'O') {
        return false;
    }
    if (board[r][c] != BLANK) {
        return false;
    }

    board[r][c] = sym;
    move_history.push_back({r, c});
    ++n_moves;

    if (n_moves > 6 && !move_history.empty()) {
        auto [old_r, old_c] = move_history.front();
        move_history.pop_front();
        board[old_r][old_c] = BLANK;
    }

    return true;
}

bool Infinity_XOboard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

    for (int r = 0; r < rows; ++r) {
        if (board[r][0] == sym && board[r][1] == sym && board[r][2] == sym) {
            return true;
        }
    }

    for (int c = 0; c < columns; ++c) {
        if (board[0][c] == sym && board[1][c] == sym && board[2][c] == sym) {
            return true;
        }
    }

    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) {
        return true;
    }

    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) {
        return true;
    }

    return false;
}

bool Infinity_XOboard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return false;
}

std::vector<bgf::Move<char>> Infinity_XOboard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}