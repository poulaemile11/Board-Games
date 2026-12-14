#include "Obstacles_Tic_Tac_Toe.h"

#include <algorithm>
#include <iostream>
#include <limits>
#include <random>


obstacles_tic_tac_toe_board::obstacles_tic_tac_toe_board()
    : bgf::Board<char>(6, 6, BLANK) {
}

bool obstacles_tic_tac_toe_board::update_board(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    bgf::Player<char> current_probe("Check", sym, bgf::PlayerType::HUMAN);
    if (n_moves % 2 == 0 && !is_win(current_probe)) {
        std::vector<bgf::Move<char> > empty_cells = get_valid_moves(sym);
        if (!empty_cells.empty()) {
            static std::mt19937 rng(std::random_device{}());
            std::shuffle(empty_cells.begin(), empty_cells.end(), rng);

            int obstacles_to_add = std::min(2, static_cast<int>(empty_cells.size()));
            for (int i = 0; i < obstacles_to_add; ++i) {
                board[empty_cells[i].get_x()][empty_cells[i].get_y()] = '#';
            }
        }
    }
    return true;
}

bool obstacles_tic_tac_toe_board::undo_move(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool obstacles_tic_tac_toe_board::is_win(const bgf::Player<char> &player) const {
    char s = player.get_symbol();
    int dx[4] = {0, 1, 1, 1};
    int dy[4] = {1, 0, 1, -1};

    for (int r = 0; r < 6; ++r) {
        for (int c = 0; c < 6; ++c) {
            if (board[r][c] != s) continue;

            for (int d = 0; d < 4; ++d) {
                int count = 0;

                for (int k = 0; k < 4; ++k) {
                    int nr = r + k * dx[d];
                    int nc = c + k * dy[d];
                    if (nr >= 0 && nr < 6 && nc >= 0 && nc < 6 && board[nr][nc] == s)
                        count++;
                    else
                        break;
                }
                if (count == 4) return true;
            }
        }
    }

    return false;
}

bool obstacles_tic_tac_toe_board::is_draw(const bgf::Player<char> &player) const {
    return !is_win(player) && get_valid_moves(player.get_symbol()).empty();
}

std::unique_ptr<bgf::Board<char> > obstacles_tic_tac_toe_board::clone() const {
    return std::make_unique<obstacles_tic_tac_toe_board>(*this);
}

std::vector<bgf::Move<char> > obstacles_tic_tac_toe_board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char> > moves;
    moves.reserve(36 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
