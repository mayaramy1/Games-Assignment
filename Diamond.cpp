#include "Diamond.h"
#include <iostream>
#include <cstdlib>
#include <limits>

using namespace bgf;

//=============================== DiamondBoard ===============================  

DiamondBoard::DiamondBoard() : Board(SIZE, SIZE, INVALID) {
    for (int i = 0; i < SIZE; ++i) 
        for (int j = 0; j < SIZE; ++j) 
            if (is_playable(i, j)) 
                board[i][j] = BLANK;
            
        
    
}

bool DiamondBoard::is_playable(int x, int y) const {
    return (x + y >= CENTER) && (x + y <= SIZE - 1 + CENTER) && (y - x <= CENTER) && (x - y <= CENTER);
}

bool DiamondBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)  return false;
    if (sym != 'X' && sym != 'O')  return false;

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol())  return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool DiamondBoard::has_line(char s, int x, int y, int dx, int dy, int len) const {
    for (int k = 0; k < len; ++k) {
        int cx = x + k * dx;
        int cy = y + k * dy;
        if (!in_bounds(cx, cy) || board[cx][cy] != s) return false;
    }
    return true;
}

bool DiamondBoard::is_win(const Player<char>& player) const {
    char s = player.get_symbol();

    const int dx[4] = { 0, 1, 1, 1 };
    const int dy[4] = { 1, 0, 1, -1 };


    bool has3[4] = { false, false, false, false };
    bool has4[4] = { false, false, false, false };

    for (int i = 0; i < SIZE; ++i) 
        for (int j = 0; j < SIZE; ++j) 
            for (int d = 0; d < 4; ++d) {
                if (has_line(s, i, j, dx[d], dy[d], 3)) has3[d] = true;
                if (has_line(s, i, j, dx[d], dy[d], 4)) has4[d] = true;
            }
    

    for (int a = 0; a < 4; ++a)
        for (int b = 0; b < 4; ++b) {
            if (a != b && has3[a] && has3[b]) return true;
        }
    return false;
}

bool DiamondBoard::is_draw(const Player<char>& player) const {
    return n_moves == 25 && !is_win(player);
}

std::unique_ptr<Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK) 
                moves.emplace_back(i, j, symbol);
    return moves;
}

//=============================== DiamondUI ===============================

DiamondUI::DiamondUI() : ConsoleUI<char>(3) {}

std::array<std::shared_ptr<Player<char>>, 2> DiamondUI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };

    display_message("\n=== Diamond Tic-Tac-Toe: make a line of 3 AND a line of 4! ===");
    display_message("Playable cells are the '.' ones (rows/columns 0 to 6).\n");

    for (int i = 0; i < 2; ++i) {
        std::string label = std::string("Player ") + symbols[i];
        std::string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        if (type == PlayerType::HUMAN)
            players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        else
            players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);
    }
    return players;
}

std::optional<Move<char>> DiamondUI::get_human_move(const Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }
    return Move<char>(x, y, player.get_symbol());
}