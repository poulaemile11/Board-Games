#include <iostream>
#include "5x5_Tic_Tac_Toe.h"
#include <limits>
#include "BoardGame_Framework.h"

using namespace std;


FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(5) {
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    if (n_moves >= max_moves) {
        return false;
    }
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

if (!in_bounds(x, y) || board[x][y] != move.get_symbol()) {
    return false;
}

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
int FiveByFiveBoard::count_sequences(char symbol) const {
    int count = 0;

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j <= 2; ++j) {
            if (board[i][j] == symbol && board[i][j + 1] == symbol && board[i][j + 2] == symbol) {
                count++;
            }
        }
    }

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j <= 2; ++j) {
            if (board[j][i] == symbol && board[j + 1][i] == symbol && board[j + 2][i] == symbol) {
                count++;
            }
        }
    }

    for (int i = 0; i <= 2; ++i) {
        for (int j = 0; j <= 2; ++j) {
            if (board[i][j] == symbol && board[i + 1][j + 1] == symbol && board[i + 2][j + 2] == symbol) {
                count++;
            }
        }
    }

    for (int i = 0; i <= 2; ++i) {
        for (int j = 2; j < 5; ++j) {
            if (board[i][j] == symbol && board[i + 1][j - 1] == symbol && board[i + 2][j - 2] == symbol) {
                count++;
            }
        }
    }

    return count;
}
bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < max_moves) {
        return false;
    }
    char s = player.get_symbol();
    char opponent = (s == 'X') ? 'O' : 'X';
    int count = 0;
    
   
    return count_sequences(s) > count_sequences(opponent);
    
       
}
bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < max_moves) {
        return false;
    }
    char s = player.get_symbol();
    char opponent = (s == 'X') ? 'O' : 'X';
    int count = 0;
    
   
    return count_sequences(s) < count_sequences(opponent);
}


bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < max_moves)
        return false;

    char s = player.get_symbol();
    char opponent = (s == 'X') ? 'O' : 'X';

    return count_sequences(s) == count_sequences(opponent);
}



std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}




// martin 
std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };
    const std::string labels[2] = { "Player 1 (X)", "Player 2 (O)" };

       for (int i = 0; i < 2; ++i) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}
std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x = -1, y = -1;
   std::cout << player.get_name() << " (" << player.get_symbol()
          << "), enter row and column (0 to 4): ";

    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}