#include <iostream>
#include "Word_Tic_Tac_Toe.h"
#include <limits>
#include <memory>
#include <fstream>
#include <iterator>
#include <string>
#include <cctype>
#include "BoardGame_Framework.h"
namespace {
std::string loadDictionaryUpper() {
    std::ifstream ifs("dic.txt");
    if (!ifs.is_open()) {
        std::cerr << "Warning: Could not open dic.txt\n";
        return "";
    }
    std::string raw((std::istreambuf_iterator<char>(ifs)),
                    std::istreambuf_iterator<char>());
    for (char& c : raw) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return raw;
}

const std::string content = loadDictionaryUpper();
}
using namespace std;
WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!std::isalpha(static_cast<unsigned char>(sym))) {
    return false;
}
sym = static_cast<char>(std::toupper(static_cast<unsigned char>(sym)));
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}
bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    
if (!std::isalpha(static_cast<unsigned char>(sym))) {
    return false;
}
sym = static_cast<char>(std::toupper(static_cast<unsigned char>(sym)));
if (!in_bounds(x, y) || board[x][y] != sym) {
    return false;
}

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
bool WordBoard::is_win(const bgf::Player<char>& player) const {
    auto isValidWord = [&](const std::string& w) -> bool {
        if (w.size() != 3) return false;
        for (char c : w) {
            if (c == BLANK || c == ' ' || c == '\0') {
                return false;
            }
        }
        size_t pos = content.find(w);
        while (pos != std::string::npos) {
            bool leftOk = (pos == 0) || !std::isalpha(static_cast<unsigned char>(content[pos - 1]));
            bool rightOk = (pos + w.size() >= content.size()) ||
                           !std::isalpha(static_cast<unsigned char>(content[pos + w.size()]));
            if (leftOk && rightOk) {
                return true;
            }
            pos = content.find(w, pos + 1);
        }
        return false;
    };

    for (int i = 0; i < 3; ++i) {
        std::string target;
        target += board[i][0];
        target += board[i][1];
        target += board[i][2];
        if (isValidWord(target)) {
            return true;
        }
    }

    for (int j = 0; j < 3; ++j) {
        std::string target;
        target += board[0][j];
        target += board[1][j];
        target += board[2][j];
        if (isValidWord(target)) {
            return true;
        }
    }

    std::string diag1;
    diag1 += board[0][0];
    diag1 += board[1][1];
    diag1 += board[2][2];
    if (isValidWord(diag1)) {
        return true;
    }

    std::string diag2;
    diag2 += board[0][2];
    diag2 += board[1][1];
    diag2 += board[2][0];
    if (isValidWord(diag2)) {
        return true;
    }

    return false;
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9 && !is_win(player));
}




std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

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
std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };
    const std::string labels[2] = { "Player 1 (X)", "Player 2 (O)" };

       for (int i = 0; i < 2; ++i) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, );
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}
std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x = -1, y = -1;
    char sym = '\0';
    std::cout << player.get_name() << ", enter row, column, and a letter (row and column: 0 to 2): ";

    if (!(std::cin >> x >> y >> sym)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        return std::nullopt;
    }

    sym = static_cast<char>(std::toupper(static_cast<unsigned char>(sym)));
    return bgf::Move<char>(x, y, sym);
}