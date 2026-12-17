#ifndef NUMERICAL_BOARD_H
#define NUMERICAL_BOARD_H

#pragma once

#include "BoardGame_Framework.h" // Your bgf header
#include <unordered_set>
#include <vector>

using namespace std;

class Numerical_board : public bgf::Board<char>
{
private:
    unordered_set<int>places ;
    unordered_set<int>taken_places ;
    static constexpr char BLANK = ' ';
    bool line_sums_to_15(int x1, int y1, int x2, int y2, int x3, int y3) const;
public:
    Numerical_board();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    ~Numerical_board()=default;
};

#endif // NUMERICAL_BOARD_H