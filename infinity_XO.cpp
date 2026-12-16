
#include "infinity_XO.h"
#include <limits>

Infinity_XOboard::Infinity_XOboard()
    : bgf::Board<char>(3, 3, BLANK) {}

bool Infinity_XOboard::has_three(char symbol) const
{
    for (int r = 0; r < 3; r++)
    {
        if (board[r][0] == symbol &&
            board[r][1] == symbol &&
            board[r][2] == symbol)
            return true;
    }

    for (int c = 0; c < 3; c++)
    {
        if (board[0][c] == symbol &&
            board[1][c] == symbol &&
            board[2][c] == symbol)
            return true;
    }

    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol)
        return true;

    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol)
        return true;

    return false;
}

bool Infinity_XOboard::update_board(const bgf::Move<char>& move)
{
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (r < 0 || r >= rows || c < 0 || c >= columns)
        return false;

    if (sym != 'X' && sym != 'O')
        return false;

    if (board[r][c] != BLANK)
        return false;

    board[r][c] = sym;
    move_history.push_back({r, c});
    ++n_moves;

    if (has_three(sym))
        winning_symbol = sym;

    if (move_history.size() > 6)
    {
        auto old_move = move_history.front();
        move_history.pop_front();

        board[old_move.first][old_move.second] = BLANK;
    }

    return true;
}

bool Infinity_XOboard::is_win(const bgf::Player<char>& player) const
{
    return winning_symbol == player.get_symbol();
}

bool Infinity_XOboard::is_draw(const bgf::Player<char>& player) const
{
    (void)player;
    return false;
}

std::vector<bgf::Move<char>> Infinity_XOboard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < columns; c++)
        {
            if (board[r][c] == BLANK)
                moves.emplace_back(r, c, symbol);
        }
    }

    return moves;
}

Infinity_XOConsoleUI::Infinity_XOConsoleUI()
    : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
Infinity_XOConsoleUI::setup_players()
{
    auto create_player = [this](const std::string& label, char symbol)
    {
        std::string name;
        int choice;

        std::cout << "Enter " << label << " name: ";
        std::getline(std::cin >> std::ws, name);

        std::cout << "Choose player type:\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random Computer\n";
        std::cout << "> ";

        while (!(std::cin >> choice) || (choice != 1 && choice != 2))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Enter 1 or 2: ";
        }

        if (choice == 2)
            return std::shared_ptr<bgf::Player<char>>(
                std::make_shared<bgf::RandomPlayer<char>>(name, symbol));

        return std::shared_ptr<bgf::Player<char>>(
            std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN));
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
Infinity_XOConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;

    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";

    while (!(std::cin >> x >> y) ||
           x < 0 || x > 2 || y < 0 || y > 2)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Enter two numbers from 0 to 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
