#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace games5x5 {

class FiveByFiveBoard : public bgf::Board<char> {
public:
    static constexpr int SIZE = 5;
    static constexpr int MAX_MOVES = 24;
    static constexpr char EMPTY_CELL = '.';

    FiveByFiveBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;

    int count_three_in_a_row(char symbol) const;
    int evaluate_board(char maximizing_symbol, char minimizing_symbol) const;

private:
    char p1_symbol_ = 'X';
    char p2_symbol_ = 'O';

    static char normalize_symbol(char sym);
    bool is_empty_cell(int r, int c) const;
};

class FiveByFiveConsoleUI : public bgf::ConsoleUI<char> {
public:
    FiveByFiveConsoleUI() = default;

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

class FiveByFiveSmartAI : public bgf::Player<char> {
public:
    FiveByFiveSmartAI(std::string name, char symbol, char opponent_symbol, int max_depth = 4);

    std::optional<bgf::Move<char>> choose_move() override;

private:
    char opponent_symbol_;
    int max_depth_;

    int minimax(FiveByFiveBoard& board, int depth, int alpha, int beta, bool is_maximizing);
};

} 