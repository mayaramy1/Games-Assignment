#pragma once

#include "BoardGame_Framework.h"
#include <vector>
#include <utility>

class InfinityBoard : public bgf::Board<char> {
private:
    std::vector<std::pair<int, int>> moveHistory;

public:
    InfinityBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
 
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

};