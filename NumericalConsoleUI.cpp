#include "NumericalConsoleUI.h"

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
NumericalConsoleUI::setup_players() {

    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {

        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        case bgf::PlayerType::AI:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            );
        }
    };

    return {
        create_player("Odd Player", 'O'),
        create_player("Even Player", 'E')
    };
}

std::optional<bgf::Move<char>>
NumericalConsoleUI::get_human_move(const bgf::Player<char>& player) {

    int x, y;
    char number;

    std::cout << "\n" << player.get_name()
              << ", enter row, column and number: ";

    std::cin >> x >> y >> number;

    if (std::cin.fail() || x < 0 || x > 2 ||
    y < 0 || y > 2 || number < '1' || number > '9') {

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        display_message("Invalid input. Try again.");
        return std::nullopt;
    }

    return bgf::Move<char>(x, y, number);
}