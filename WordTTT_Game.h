#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

namespace wordttt {

class WordTTTBoard : public bgf::Board<char> {
public:
    static constexpr int SIZE = 3;
    static constexpr char EMPTY_CELL = '.';

    explicit WordTTTBoard(std::string dictionary_path = "dic.txt");

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;

    bool has_any_valid_word() const;
    bool is_valid_word(const std::string& word) const;
    const std::unordered_set<std::string>& get_dictionary() const { return dictionary_; }
    const std::vector<char>& get_candidate_letters() const { return candidate_letters_; }

private:
    std::string dictionary_path_;
    std::unordered_set<std::string> dictionary_;
    std::vector<char> candidate_letters_;

    void load_dictionary(const std::string& path);
    static char normalize_letter(char ch);
};

class WordTTTConsolveUI : public bgf::ConsoleUI<char> {
public:
    explicit WordTTTConsolveUI(std::string dictionary_path = "dic.txt");

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;

private:
    std::string dictionary_path_;
};

class WordTTTSmartAI : public bgf::Player<char> {
public:
    WordTTTSmartAI(std::string name, char symbol, int max_depth = 3);

    std::optional<bgf::Move<char>> choose_move() override;

private:
    int max_depth_;

    int evaluate_terminal_or_leaf(const WordTTTBoard& board, bool maximizing_just_moved) const;
    int minimax(WordTTTBoard& board, int depth, int alpha, int beta, bool is_maximizing);
};

} 