#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include<map>
#include<utility>

class four_in_a_row : public bgf::Board<char> {
public:
    four_in_a_row();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    bool undo_move(const bgf::Move<char>& move) override;
};
class four_in_a_row_UI : public bgf::ConsoleUI<char> {
public:
    four_in_a_row_UI() : bgf::ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
class Four_in_a_row_AIPlayer : public bgf::Player<char> {
public:
    Four_in_a_row_AIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
private:
    bool wins_if_played(bgf::Board<char>& b, const bgf::Move<char>& m, const bgf::Player<char>& who) const;
};
