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


// tona ==================

obstacles_tic_tac_toe_player::obstacles_tic_tac_toe_player(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char obstacles_tic_tac_toe_player::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int obstacles_tic_tac_toe_player::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> obstacles_tic_tac_toe_player::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}


obstacles_tic_tac_toe_ui::obstacles_tic_tac_toe_ui()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> obstacles_tic_tac_toe_ui::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<obstacles_tic_tac_toe_player>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> obstacles_tic_tac_toe_ui::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}