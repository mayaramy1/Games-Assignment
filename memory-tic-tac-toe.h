#pragma once
#include "BoardGame_Framework.h"
#include <memory>
#include <vector>

namespace memory_tic_tac_toe {

class MemoryTicTacToeBoard : public bgf::Board<char> {
public:
    static constexpr int SIZE = 3;
    static constexpr char EMPTY_CELL = '.';
    static constexpr char HIDDEN_CELL = '?';

    MemoryTicTacToeBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<std::vector<char>> get_display_matrix() const override;

private:
    static char normalize_symbol(char sym);
    bool has_three_in_a_row(char symbol) const;
};

} 