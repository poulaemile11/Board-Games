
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
class obstacles_tic_tac_toe_player : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    obstacles_tic_tac_toe_player(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};


class obstacles_tic_tac_toe_ui : public bgf::ConsoleUI<char> {
public:
    obstacles_tic_tac_toe_ui();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif