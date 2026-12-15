#pragma once
#include <vector>
#include <iostream>
#include <memory>
#include <array>
#include <optional>
#include "BoardGame_Framework.h"
#ifndef WORD_BOARD_H
#define WORD_BOARD_H

class WordBoard : public bgf::Board<char>{
    private:
        static constexpr char BLANK = ' ';
        

    public :
        
        WordBoard() : bgf::Board<char>(3, 3, BLANK) {}
        virtual bool update_board(const bgf::Move<char>& move) override;
        virtual bool is_win(const bgf::Player<char>& player) const override;    
        virtual bool is_draw(const bgf::Player<char>& player) const override;
    
        virtual bool undo_move(const bgf::Move<char>& move) override;
        virtual std::unique_ptr<bgf::Board<char>> clone() const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

};
    class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};




#endif 