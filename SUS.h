#ifndef BOARD_GAMES_SUS_H
#define BOARD_GAMES_SUS_H



#pragma once

#include "BoardGame_Framework.h" // Your bgf header
#include <vector>
#include <array>
#include <memory>
#include <string>
#include <optional>

class Sus_board : public bgf::Board <char> {
    private:
    static constexpr char BLANK = ' ';
    static constexpr char S='S';
    static constexpr char U='U';
    int s_score=0;
    int u_score=0;
    int count_new_sus(int r, int c) const;
    public:
    Sus_board();
    ~Sus_board()=default;
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves( char symbol) const override;
};
class Sus_UI : public bgf::ConsoleUI<char> {
    public:
    explicit Sus_UI(int width = 3);
    ~Sus_UI() = default;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;

};
#endif