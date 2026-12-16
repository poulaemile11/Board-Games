#include "SUS.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <memory>
#include <vector>
#include "BoardGame_Framework.h"
using namespace std;
Sus_board::Sus_board():bgf::Board<char>(3,3,BLANK) {
    s_score = 0;
    n_moves = 0;
    u_score = 0;

}

int Sus_board::count_new_sus(int r, int c) const {
    auto is_sus_line = [&](int x1, int y1, int x2, int y2, int x3, int y3) -> int {
        return (board[x1][y1] == S && board[x2][y2] == U && board[x3][y3] == S) ? 1 : 0;
    };

    int total = 0;
    total += is_sus_line(r, 0, r, 1, r, 2);
    total += is_sus_line(0, c, 1, c, 2, c);

    if (r == c) {
        total += is_sus_line(0, 0, 1, 1, 2, 2);
    }
    if (r + c == 2) {
        total += is_sus_line(0, 2, 1, 1, 2, 0);
    }

    return total;
}

bool Sus_board::update_board(const bgf::Move<char> &move) {
    int c=move.get_y();
    int r=move.get_x();
    int sym= move.get_symbol();
    if (!in_bounds(r,c)||board[r][c]!=BLANK) {
        return false;
    }
    if (sym !=S && sym !=U) {
        return false;
    }
    board[r][c] = sym;
    n_moves++;
    int gained= count_new_sus(r,c);
    if (sym == S) {
        s_score += gained;
    }
    if (sym == U) {
        u_score += gained;
    }
    return true;
}

bool Sus_board::is_win(const bgf::Player<char> &player) const {
    if (n_moves < rows*columns) {
        return false;
    }
    int sym = player.get_symbol();
    if (sym ==S) {
    return s_score>u_score;
    }
    else if (sym ==U) {
        return u_score>s_score;
    }
    else {
        return false;
    }
}
bool Sus_board::is_draw(const bgf::Player<char>&player) const {
    if (n_moves == rows*columns && s_score == u_score) {
        return true;
    }
    else {
        return false;
    }
}

std::vector<bgf::Move<char> > Sus_board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int x=0; x<rows; ++x) {
        for (int y=0; y<columns; ++y) {
            if (board[x][y]==BLANK) {
                moves.emplace_back(x,y,symbol);
            }
        }
    }
    return moves;
}

Sus_UI::Sus_UI(int width) : bgf::ConsoleUI<char>(width) {}

std::optional<bgf::Move<char>> Sus_UI::get_human_move(const bgf::Player<char>& player) {
    std::cout << player.get_name() << " enter row and col: ";
    int r = 0;
    int c = 0;
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> Sus_UI::setup_players() {
    std::string name1 = prompt_player_name("Player 1");
    bgf::PlayerType type1 = prompt_player_type("Player 1 ");

    std::string name2 = prompt_player_name("Player 2 ");
    bgf::PlayerType type2 = prompt_player_type("Player 2 ");

    std::shared_ptr<bgf::Player<char>> p1 =
        (type1 == bgf::PlayerType::RANDOM)
            ? std::make_shared<bgf::RandomPlayer<char>>(name1, 'S')
            : std::make_shared<bgf::Player<char>>(name1, 'S', type1);

    std::shared_ptr<bgf::Player<char>> p2 =
        (type2 == bgf::PlayerType::RANDOM)
            ? std::make_shared<bgf::RandomPlayer<char>>(name2, 'U')
            : std::make_shared<bgf::Player<char>>(name2, 'U', type2);

    return {p1, p2};
}