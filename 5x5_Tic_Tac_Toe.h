#pragma once
#include <vector>
#include <iostream>
#include <memory>
#include <array>
#include <optional>
#include "BoardGame_Framework.h"
#ifndef FIVE_BY_FIVE_BOARD_H
#define FIVE_BY_FIVE_BOARD_H

#include "BoardGame_Framework.h"
class FiveByFiveBoard : public bgf::Board<char>{
    private:
        static constexpr char BLANK = ' ';
        static constexpr int max_moves = 24;
        int count_sequences(char symbol) const;
        
    public :
        
        FiveByFiveBoard() : bgf::Board<char>(5, 5, BLANK) {}
        virtual bool update_board(const bgf::Move<char>& move) override;
        virtual bool is_win(const bgf::Player<char>& player) const override;    
        virtual bool is_draw(const bgf::Player<char>& player) const override;
        virtual bool is_lose(const bgf::Player<char>& player) const override;
    
        virtual bool undo_move(const bgf::Move<char>& move) override;
        virtual std::unique_ptr<bgf::Board<char>> clone() const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

};
    class FiveByFiveConsoleUI : public bgf::ConsoleUI<char> {
    public:
    FiveByFiveConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
        
};

#endif 