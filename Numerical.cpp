#include "Numerical.h"

using namespace bgf;










/*UI*/


std::array<std::shared_ptr<Player<int>>, 2> NumUI::setup_players() {
    std::array<std::shared_ptr<Player<int>>, 2> players;

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + (i == 0 ? " (odd numbers)" : " (even numbers)");
        int symbol = i + 1;  

        std::cout << label << " - 1. Human  2. Random\n> ";
        int choice;
      while (!(std::cin >> choice) || choice < 1 || choice > 2 ) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter either 1 or 2 : ";
    }


        if (choice == 1) {
            std::string name = prompt_player_name(label);
            players[i] = std::make_shared<Player<int>>(name, symbol, PlayerType::HUMAN);
        } else {
            players[i] = std::make_shared<RandomPlayer<int>>("Computer " + std::to_string(i + 1), symbol);
        }
    }
    return players;
}

std::optional<Move<int>> NumUI::get_human_move(const Player<int>& player) {
    std::cout << player.get_name() << ", enter row column number: ";
    int x, y, n;
    while (!(std::cin >> x >> y >>n) || x < 0 || x > 2 || y < 0 || y > 2 || n < 1 || n > 9) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter three correct numbers ";
    }

    return Move<int>(x, y, n);
}
