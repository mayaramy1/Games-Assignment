#include "Numerical.h"
#include <iostream>
#include <limits>

using namespace bgf;

// ==================== NumericalBoard ====================


NumericalBoard::NumericalBoard()
    : Board<int>(3,3,BLANK) {

    }

    bool NumericalBoard::is_used(int n) const {
        for (const auto& row : board)
            for (int cell : row)
                if (cell == n) return true;
        return false;

    }

    bool NumericalBoard::line_wins(int a,int b,int c) {
        return a != BLANK && b != BLANK && c != BLANK && a + b + c == TARGET;

    }

    bool NumericalBoard::update_board(const Move<int>& move) {
        int x = move.get_x();
        int y = move.get_y();
        int num = move.get_symbol();

        if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
        if (num < 1 || num > 9) return false;
        if ((num % 2 == 1) != is_odd_turn()) return false;
        if (is_used(num)) return false;
        
        board[x][y] = num;
        ++n_moves;
        return true;

    }
    bool NumericalBoard::undo_move(const Move<int>& move) {
        int x = move.get_x();
        int y = move.get_y();

        if (!in_bounds(x,y) || board[x][y] != move.get_symbol() || board[x][y] == BLANK)
            return false;

            board [x][y] = BLANK;
            --n_moves;
            return true;


    } 

    bool NumericalBoard::is_win(const Player<int>&) const {
        for (int i = 0; i < 3; ++i) {
            if (line_wins(board[i][0], board[i][1], board[i][2])) return true;
            if (line_wins(board[0][i], board[1][i], board[2][i])) return true;
        }
        return line_wins(board[0][0], board[1][1], board[2][2]) ||
               line_wins(board[0][2], board[1][1], board[2][0]);
    }

    bool NumericalBoard::is_draw(const Player<int>& player) const {
        return n_moves == 9 && !is_win(player);
    }

    std::unique_ptr<Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}

    std::vector<Move<int>> NumericalBoard::get_valid_moves(int) const {
        std::vector<Move<int>> moves;

         std::vector<int> available;
    for (int n = is_odd_turn() ? 1 : 2; n <= 9; n += 2)
        if (!is_used(n)) available.push_back(n);


        for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                for (int n : available)
                    moves.emplace_back(i, j, n);

    return moves;




  } 
    
    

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
    if(player.get_symbol()==1){
    std::cout << player.get_name() << ", enter row column number odd value: ";}
    else{
    std::cout << player.get_name() << ", enter row column number even value: ";
    }
    int x, y, n;
    while (!(std::cin >> x >> y >>n) || x < 0 || x > 2 || y < 0 || y > 2 || n < 1 || n > 9) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter three correct numbers ";
    }

    return Move<int>(x, y, n);
}
