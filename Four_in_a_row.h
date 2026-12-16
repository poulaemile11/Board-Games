#ifndef BOARD_GAMES_FOUR_IN_A_ROW_H
#define BOARD_GAMES_FOUR_IN_A_ROW_H
#pragma once
#include "BoardGame_Framework.h"
#include <vector>
#include <array>
#include <memory>
#include <optional>
class FourinRow_board : public bgf::Board<char> {
    private:
    static constexpr char BLANK = ' ';
    bool has_four_in_row(char sym) const;
    public:
    FourinRow_board();
    ~FourinRow_board()=default;
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class FourinRow_UI : public bgf::ConsoleUI<char> {
    private:
    int row;
    public:
    explicit FourinRow_UI(int row =6,int col = 7) ;
    ~FourinRow_UI()=default;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};
#endif
