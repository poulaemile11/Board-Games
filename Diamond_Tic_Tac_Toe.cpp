#include "Diamond_Tic_Tac_Toe.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>

diamond_tic_tacBoard::diamond_tic_tacBoard()
    : bgf::Board<char>(5, 5, BLANK) {
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            if ((abs(i - 2)  + abs(j - 2)) > 2) {
                board[i][j] = CANT;
            }
        }
    }
}
bool diamond_tic_tacBoard:: is_valid(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    if ((abs (x - 2)  + abs(y - 2)) <= 2) {
        return true;
    }
    return false;
}

bool diamond_tic_tacBoard::update_board(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK||!is_valid(move)) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool diamond_tic_tacBoard::undo_move(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool diamond_tic_tacBoard::is_win(const bgf::Player<char> &player) const {
    char s = player.get_symbol();
    bool has3[4] = {false, false, false, false};
    bool has4[4] = {false, false, false, false};

    int dx[4] = {0, 1, 1, 1};
    int dy[4] = {1, 0, 1, -1};

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (board[r][c] != s) continue;

            for (int d = 0; d < 4; ++d) {
                int count = 0;

                for (int k = 0; k < 4; ++k) {
                    int nr = r + k * dx[d];
                    int nc = c + k * dy[d];
                    if (nr >= 0 && nr < 5 && nc >= 0 && nc < 5 && board[nr][nc] == s)
                        count++;
                    else
                        break;
                }
                if (count >= 3) has3[d] = true;
                if (count == 4) has4[d] = true;
            }
        }
    }


    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (i != j && has4[i] && has3[j]) {
                return true;
            }
        }
    }

    return false;
}

bool diamond_tic_tacBoard::is_draw(const bgf::Player<char> &player) const {
    return n_moves == 13 && !is_win(player);
}

std::unique_ptr<bgf::Board<char> > diamond_tic_tacBoard::clone() const {
    return std::make_unique<diamond_tic_tacBoard>(*this);
}

std::vector<bgf::Move<char> > diamond_tic_tacBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char> > moves;
    moves.reserve(13 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK && abs(i - 2) + abs(j - 2) <= 2) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== XOMinimaxPlayer ====================

diamond_tic_tacMinimaxPlayer::diamond_tic_tacMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char diamond_tic_tacMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int diamond_tic_tacMinimaxPlayer::minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 100 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 100;
    if (sim_board.is_draw(self_probe)|| depth>=5) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto &move: sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    } else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto &move: sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char> > diamond_tic_tacMinimaxPlayer::choose_move() {
    const bgf::Board<char> *board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char> > sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char> > candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char> > best_move = std::nullopt;

    for (const auto &move: candidates) {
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

// ==================== XOConsoleUI ====================

diamond_tic_tacConsoleUI::diamond_tic_tacConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char> >, 2> diamond_tic_tacConsoleUI::setup_players() {
    auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char> > {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char> >(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<diamond_tic_tacMinimaxPlayer>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char> >(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char> > diamond_tic_tacConsoleUI::get_human_move(const bgf::Player<char> &player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
            << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
