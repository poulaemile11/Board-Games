#include "Numerical_board.h"
#include <algorithm>
#include <iostream>
#include <unordered_set>
#include <memory>
#include <vector>
#include "BoardGame_Framework.h"
using namespace std;

Numerical_board::Numerical_board() : bgf::Board<char>(3,3,BLANK)
{
    places={1,2,3,4,5,6,7,8,9};
    taken_places.clear();
    n_moves=0;
}
bool Numerical_board::update_board(const bgf::Move<char> &move)
{
   if ( !in_bounds(move.get_x(), move.get_y()))
   {
       return false;
   }
    int r = move.get_x();
    int c = move.get_y();
    int num;
    if (board[r][c] != BLANK)
    {
        return false;
    }
    char sym= move.get_symbol();
    if (sym >= '1' && sym <= '9')
    {
        num = sym - '0';
    }
    else
    {
        return false;
    }
if (places.find(num) == places.end())    {
        return false;
    }
    bool odd_turn = (n_moves % 2 == 0);
    bool is_odd_num = (num % 2 != 0);
    if (odd_turn != is_odd_num) {
        return false;
    }
    board[r][c] = sym;
    places.erase(num);
    taken_places.insert(num);
    n_moves++;
    return true;
}
bool Numerical_board::line_sums_to_15(int x1, int y1, int x2, int y2, int x3, int y3) const {
    char c1 = board[x1][y1];
    char c2 = board[x2][y2];
    char c3 = board[x3][y3];

    if (c1 < '1' || c1 > '9' || c2 < '1' || c2 > '9' || c3 < '1' || c3 > '9') {
        return false;
    }

    int sum = (c1 - '0') + (c2 - '0') + (c3 - '0');
    return sum == 15;
}
bool Numerical_board::is_win(const bgf::Player<char>& player) const
{
for (int i = 0; i < 3; i++)
{
    if (line_sums_to_15(i,0,i,1,i,2) == true || line_sums_to_15(0, i, 1, i, 2, i) == true
    )
    {
        return true;
    }
}
    if (line_sums_to_15(0, 0, 1, 1, 2, 2) == true|| line_sums_to_15(0, 2, 1, 1, 2, 0) == true)
    {
        return true;
    }
return false;

}

bool Numerical_board::is_draw(const bgf::Player<char>& player) const
{
    if ((n_moves == 9 || places.empty()) && !is_win(player))
    {
        return true;
    }
    else
    {
        return false;
    }
}

std::vector<bgf::Move<char>> Numerical_board::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;
    bool odd_turn = (n_moves % 2 == 0);
    for (int r = 0; r < 3; r++)
    {
        for (int c = 0; c < 3; c++)
        {
            if (board[r][c] != BLANK)
            {
                continue;
            }
            for (int num : places)
            {
                if ((num % 2 != 0) == odd_turn)
                {
                    moves.push_back(bgf::Move<char>(r, c, static_cast<char>('0' + num)));
                }
            }
        }

    }

    return moves;
}
