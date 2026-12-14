
#ifndef BOARD_GAMES_OBSTACLES_TIC_TAC_TOE_H
#define BOARD_GAMES_OBSTACLES_TIC_TAC_TOE_H

#include "BoardGame_Framework.h" // Your bgf header
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
class obstacles_tic_tac_toe_board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    obstacles_tic_tac_toe_board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};




#endif