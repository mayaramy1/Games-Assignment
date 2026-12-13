#include "memory-tic-tac-toe.h"
#include <cctype>
#include <iostream>
#include <limits>

namespace memory_tic_tac_toe {

MemoryTicTacToeBoard::MemoryTicTacToeBoard()
    : bgf::Board<char>(SIZE, SIZE, EMPTY_CELL) {
    n_moves = 0;
}

char MemoryTicTacToeBoard::normalize_symbol(char sym) {
    return static_cast<char>(std::toupper(static_cast<unsigned char>(sym)));
}

bool MemoryTicTacToeBoard::has_three_in_a_row(char symbol) const {
    char target = normalize_symbol(symbol);

    for (int i = 0; i < SIZE; ++i) {
        if (board[i][0] == target && board[i][1] == target && board[i][2] == target) {
            return true;
        }
        if (board[0][i] == target && board[1][i] == target && board[2][i] == target) {
            return true;
        }
    }

    if (board[0][0] == target && board[1][1] == target && board[2][2] == target) {
        return true;
    }
    if (board[0][2] == target && board[1][1] == target && board[2][0] == target) {
        return true;
    }

    return false;
}

bool MemoryTicTacToeBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    if (!in_bounds(r, c) || board[r][c] != EMPTY_CELL) {
        return false;
    }

    char sym = normalize_symbol(move.get_symbol());
    if (sym != 'X' && sym != 'O') {
        return false;
    }

    board[r][c] = sym;
    ++n_moves;
    return true;
}

bool MemoryTicTacToeBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    if (!in_bounds(r, c) || board[r][c] == EMPTY_CELL || n_moves <= 0) {
        return false;
    }

    board[r][c] = EMPTY_CELL;
    --n_moves;
    return true;
}

bool MemoryTicTacToeBoard::is_win(const bgf::Player<char>& player) const {
    return has_three_in_a_row(player.get_symbol());
}

bool MemoryTicTacToeBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    if (has_three_in_a_row('X') || has_three_in_a_row('O')) {
        return false;
    }
    return n_moves >= SIZE * SIZE;
}

std::vector<bgf::Move<char>> MemoryTicTacToeBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (has_three_in_a_row('X') || has_three_in_a_row('O') || n_moves >= SIZE * SIZE) {
        return moves;
    }

    char sym = normalize_symbol(symbol);
    moves.reserve(static_cast<size_t>(SIZE * SIZE - n_moves));

    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (board[r][c] == EMPTY_CELL) {
                moves.emplace_back(r, c, sym);
            }
        }
    }
    return moves;
}

std::unique_ptr<bgf::Board<char>> MemoryTicTacToeBoard::clone() const {
    return std::make_unique<MemoryTicTacToeBoard>(*this);
}

std::vector<std::vector<char>> MemoryTicTacToeBoard::get_display_matrix() const {
    std::vector<std::vector<char>> display(SIZE, std::vector<char>(SIZE, EMPTY_CELL));
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            display[r][c] = (board[r][c] == EMPTY_CELL) ? EMPTY_CELL : HIDDEN_CELL;
        }
    }
    return display;
}

MemoryTicTacToeConsoleUI::MemoryTicTacToeConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryTicTacToeConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };

    display_message("\n=== Memory Tic-Tac-Toe: placed marks are hidden, remember them! ===\n");

    for (int i = 0; i < 2; ++i) {
        std::string label = std::string("Player ") + symbols[i];
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN)
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        else
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
    }
    return players;
}

std::optional<bgf::Move<char>> MemoryTicTacToeConsoleUI::get_human_move(const bgf::Player<char>& player) {
    const int MAX = MemoryTicTacToeBoard::SIZE - 1;  
    int r, c;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to " << MAX << "): ";

    while (!(std::cin >> r >> c) || r < 0 || r > MAX || c < 0 || c > MAX) {
        if (std::cin.eof()) return std::nullopt;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and " << MAX << ": ";
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}

} 