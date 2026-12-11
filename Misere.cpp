#include "Misere.h"
#include <iostream>
#include <limits>

using namespace bgf;

// ==================== MisereBoard ====================

MisereBoard::MisereBoard() : Board<char>(3, 3, BLANK) {}

bool MisereBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (sym != 'X' && sym != 'O') return false;   
    
    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool MisereBoard::undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool MisereBoard::has_three(char s) const {
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    if ((board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s)) {
        return true;
    }
    return false;
}

bool MisereBoard::is_win(const Player<char>&) const {
    return false;
}

bool MisereBoard::is_lose(const Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool MisereBoard::is_draw(const Player<char>& player) const {
    return n_moves == 9 && !is_lose(player);
}

std::unique_ptr<Board<char>> MisereBoard::clone() const {
    return std::make_unique<MisereBoard>(*this);
}

std::vector<Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== MisereConsoleUI ====================

MisereConsoleUI::MisereConsoleUI() : ConsoleUI<char>(3) {}

std::array<std::shared_ptr<Player<char>>, 2> MisereConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> 
std::shared_ptr<Player<char>> {
        std::string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);
        
        switch (type) {
            case PlayerType::HUMAN:
            default:
                return std::make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
            case PlayerType::RANDOM:
                return std::make_shared<RandomPlayer<char>>(name, symbol);
            case PlayerType::AI:
                display_message("Smart AI is not available for this game. Defaulting to Random Computer.");
                return std::make_shared<RandomPlayer<char>>(name, symbol);
        }
    };

    display_message("\n=== Misere Tic-Tac-Toe: DON'T make three in a row! ===\n");
    return { create_player("Player X", 'X'), create_player("Player O", 'O') };
}

std::optional<Move<char>> MisereConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    std::cout <<"\n" << player.get_name() << " (" << player.get_symbol()
     << "), enter row and column (0 to 2): ";
     
    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }
    return Move<char>(x, y, player.get_symbol());
}
