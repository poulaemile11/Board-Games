#include <iostream>
#include "Word_Tic_Tac_Toe.h"
#include <limits>
#include <memory>
#include <fstream>
#include <filesystem>
#include <string>
#include <cctype>
#include <random>
#include <unordered_set>
#include "BoardGame_Framework.h"

namespace {
std::shared_ptr<const std::unordered_set<std::string>> loadDictionary() {
    namespace fs = std::filesystem;

    const std::vector<fs::path> candidates = {
        fs::path("dic.txt"),
        fs::path("..") / "dic.txt",
        fs::path("..") / ".." / "dic.txt",
        fs::path("..") / ".." / ".." / "dic.txt",
        fs::path(__FILE__).parent_path() / "dic.txt"
    };

    std::ifstream ifs;
    for (const auto& path : candidates) {
        std::error_code ec;
        if (fs::is_regular_file(path, ec)) {
            ifs.open(path);
            if (ifs.is_open()) {
                break;
            }
        }
    }

    auto words = std::make_shared<std::unordered_set<std::string>>();
    if (!ifs.is_open()) {
        std::cerr << "Warning: Could not open dic.txt\n";
        return words;
    }

    std::string token;
    while (ifs >> token) {
        for (char& c : token) {
            c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        }
        words->insert(std::move(token));
    }
    return words;
}
} // namespace

using namespace std;

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK), dictionary(loadDictionary()) {
}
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
    (void)player;
    if (!dictionary || dictionary->empty()) {
        return false;
    }

    auto isValidWord = [&](char a, char b, char c) -> bool {
        if (a == BLANK || b == BLANK || c == BLANK) {
            return false;
        }
        std::string w{a, b, c};
        return dictionary->find(w) != dictionary->end();
    };

    for (int i = 0; i < 3; ++i) {
        if (isValidWord(board[i][0], board[i][1], board[i][2]) ||
            isValidWord(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }

    return isValidWord(board[0][0], board[1][1], board[2][2]) ||
           isValidWord(board[0][2], board[1][1], board[2][0]);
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




std::optional<bgf::Move<char>> WordRandomPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::vector<bgf::Move<char>> moves = board->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    std::uniform_int_distribution<size_t> moveDist(0, moves.size() - 1);
    std::uniform_int_distribution<int> letterDist(0, 25);

    const bgf::Move<char>& chosen = moves[moveDist(rng)];
    char randomLetter = static_cast<char>('A' + letterDist(rng));

    return bgf::Move<char>(chosen.get_x(), chosen.get_y(), randomLetter);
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
            players[i] = std::make_shared<WordRandomPlayer>(name, symbols[i]);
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

    if (!std::isalpha(static_cast<unsigned char>(sym))) {
        return std::nullopt;
    }

    sym = static_cast<char>(std::toupper(static_cast<unsigned char>(sym)));
    return bgf::Move<char>(x, y, sym);
}