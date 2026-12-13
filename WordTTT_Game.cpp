#include "WordTTT_Game.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <set>
#include <stdexcept>
#include <utility>

namespace wordttt {

namespace {

struct LineCoords {
    int r1, c1, r2, c2, r3, c3;
};

constexpr std::array<LineCoords, 8> ALL_LINES = {{
    {0, 0, 0, 1, 0, 2},
    {1, 0, 1, 1, 1, 2},
    {2, 0, 2, 1, 2, 2},
    {0, 0, 1, 0, 2, 0},
    {0, 1, 1, 1, 2, 1},
    {0, 2, 1, 2, 2, 2},
    {0, 0, 1, 1, 2, 2},
    {0, 2, 1, 1, 2, 0}
}};

std::vector<bgf::Move<char>> generate_smart_moves(const WordTTTBoard& board) {
    struct ScoredMove {
        bgf::Move<char> move;
        int priority;
    };

    const auto& grid = board.get_board_matrix();
    const auto& letters = board.get_candidate_letters();
    std::vector<ScoredMove> scored;

    for (int r = 0; r < WordTTTBoard::SIZE; ++r) {
        for (int c = 0; c < WordTTTBoard::SIZE; ++c) {
            if (grid[r][c] != WordTTTBoard::EMPTY_CELL) continue;

            int pos_bonus = (r == 1 && c == 1) ? 4
                          : ((r == 0 || r == 2) && (c == 0 || c == 2)) ? 2 : 1;

            for (char ch : letters) {
                int line_potential = 0;
                bool creates_threat = false;

                for (const auto& line : ALL_LINES) {
                    int idx = -1;
                    if (line.r1 == r && line.c1 == c) idx = 0;
                    else if (line.r2 == r && line.c2 == c) idx = 1;
                    else if (line.r3 == r && line.c3 == c) idx = 2;
                    if (idx == -1) continue;

                    char cells[3] = {
                        grid[line.r1][line.c1],
                        grid[line.r2][line.c2],
                        grid[line.r3][line.c3]
                    };
                    cells[idx] = ch;

                    int filled = (cells[0] != WordTTTBoard::EMPTY_CELL)
                               + (cells[1] != WordTTTBoard::EMPTY_CELL)
                               + (cells[2] != WordTTTBoard::EMPTY_CELL);

                    if (filled == 3) {
                        std::string fwd = {cells[0], cells[1], cells[2]};
                        std::string bwd = {cells[2], cells[1], cells[0]};
                        if (board.is_valid_word(fwd) || board.is_valid_word(bwd)) {
                            line_potential += 1000;
                        }
                    } else if (filled == 2) {
                        int empty_slot = (cells[0] == WordTTTBoard::EMPTY_CELL) ? 0
                                       : (cells[1] == WordTTTBoard::EMPTY_CELL) ? 1 : 2;
                        for (char third : letters) {
                            char trial[3] = {cells[0], cells[1], cells[2]};
                            trial[empty_slot] = third;
                            std::string fwd = {trial[0], trial[1], trial[2]};
                            std::string bwd = {trial[2], trial[1], trial[0]};
                            if (board.is_valid_word(fwd) || board.is_valid_word(bwd)) {
                                line_potential += 15;
                                creates_threat = true;
                                break;
                            }
                        }
                    } else if (filled == 1 && board.get_n_moves() <= 1) {
                        if (ch == 'A' || ch == 'E' || ch == 'O' || ch == 'S' || ch == 'T' || ch == 'R') {
                            line_potential += 5;
                        }
                    }
                }

                if (line_potential > 0 || creates_threat) {
                    scored.push_back({bgf::Move<char>(r, c, ch), line_potential + pos_bonus});
                }
            }
        }
    }

    if (scored.empty()) {
        return board.get_valid_moves('?');
    }

    std::sort(scored.begin(), scored.end(), [](const ScoredMove& a, const ScoredMove& b) {
        return a.priority > b.priority;
    });

   if (scored.size() > 36) {
        scored.erase(scored.begin() + 36, scored.end());
    }

    std::vector<bgf::Move<char>> result;
    result.reserve(scored.size());
    for (auto& item : scored) {
        result.push_back(std::move(item.move));
    }
    return result;
}

}

WordTTTBoard::WordTTTBoard(std::string dictionary_path)
    : bgf::Board<char>(SIZE, SIZE, EMPTY_CELL),
      dictionary_path_(std::move(dictionary_path)) {
    n_moves = 0;
    load_dictionary(dictionary_path_);
}

char WordTTTBoard::normalize_letter(char ch) {
    unsigned char uc = static_cast<unsigned char>(ch);
    if (!std::isalpha(uc)) {
        return '\0';
    }
    return static_cast<char>(std::toupper(uc));
}

void WordTTTBoard::load_dictionary(const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open()) {
        throw std::runtime_error("Failed to open dictionary file: " + path);
    }

    dictionary_.clear();
    std::set<char> letter_set;
    std::string token;

    while (in >> token) {
        std::string cleaned;
        cleaned.reserve(token.size());
        for (char ch : token) {
            char norm = normalize_letter(ch);
            if (norm != '\0') {
                cleaned.push_back(norm);
            }
        }

        if (cleaned.size() == 3) {
            dictionary_.insert(cleaned);
            for (char c : cleaned) {
                letter_set.insert(c);
            }
        }
    }

    if (dictionary_.empty()) {
        throw std::runtime_error("Dictionary file contains no valid 3-letter words: " + path);
    }

    candidate_letters_.assign(letter_set.begin(), letter_set.end());
}

bool WordTTTBoard::is_valid_word(const std::string& word) const {
    return dictionary_.find(word) != dictionary_.end();
}

bool WordTTTBoard::has_any_valid_word() const {
    for (const auto& line : ALL_LINES) {
        char a = board[line.r1][line.c1];
        char b = board[line.r2][line.c2];
        char c = board[line.r3][line.c3];

        if (a != EMPTY_CELL && b != EMPTY_CELL && c != EMPTY_CELL) {
            std::string forward = {a, b, c};
            std::string backward = {c, b, a};
            if (is_valid_word(forward) || is_valid_word(backward)) {
                return true;
            }
        }
    }
    return false;
}

bool WordTTTBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    if (!in_bounds(r, c) || board[r][c] != EMPTY_CELL) {
        return false;
    }

    char letter = normalize_letter(move.get_symbol());
    if (letter == '\0') {
        return false;
    }

    board[r][c] = letter;
    ++n_moves;
    return true;
}

bool WordTTTBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    if (!in_bounds(r, c) || board[r][c] == EMPTY_CELL || n_moves <= 0) {
        return false;
    }

    board[r][c] = EMPTY_CELL;
    --n_moves;
    return true;
}

bool WordTTTBoard::is_win(const bgf::Player<char>& player) const {
    (void)player;
    return has_any_valid_word();
}

bool WordTTTBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    if (has_any_valid_word()) {
        return false;
    }
    return n_moves >= SIZE * SIZE;
}

std::vector<bgf::Move<char>> WordTTTBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (has_any_valid_word() || n_moves >= SIZE * SIZE) {
        return moves;
    }

    char specific = normalize_letter(symbol);
    const std::vector<char>& letters = (specific != '\0')
        ? std::vector<char>{specific}
        : candidate_letters_;

    moves.reserve(static_cast<size_t>(SIZE * SIZE - n_moves) * letters.size());
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (board[r][c] == EMPTY_CELL) {
                for (char ch : letters) {
                    moves.emplace_back(r, c, ch);
                }
            }
        }
    }
    return moves;
}

std::unique_ptr<bgf::Board<char>> WordTTTBoard::clone() const {
    return std::make_unique<WordTTTBoard>(*this);
}

WordTTTConsolveUI::WordTTTConsolveUI(std::string dictionary_path)
    : dictionary_path_(std::move(dictionary_path)) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordTTTConsolveUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1);
        std::string name = prompt_player_name(label);
        bgf::PlayerType ptype = prompt_player_type(label);

        if (ptype == bgf::PlayerType::HUMAN) {
            players[i] = std::make_shared<bgf::Player<char>>(name, '?', bgf::PlayerType::HUMAN);
        } else if (ptype == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, '?');
        } else {
            players[i] = std::make_shared<WordTTTSmartAI>(name, '?', 3);
        }
    }

    return players;
}

std::optional<bgf::Move<char>> WordTTTConsolveUI::get_human_move(const bgf::Player<char>& player) {
    int r = -1, c = -1;
    char letter = '\0';

    std::cout << player.get_name() << ", enter row [0..2], col [0..2], and letter [A-Z]: ";
    if (!(std::cin >> r >> c >> letter)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    if (!std::isalpha(static_cast<unsigned char>(letter))) {
        return std::nullopt;
    }

    letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    return bgf::Move<char>(r, c, letter);
}

WordTTTSmartAI::WordTTTSmartAI(std::string name, char symbol, int max_depth)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI),
      max_depth_(std::max(1, max_depth)) {}

int WordTTTSmartAI::evaluate_terminal_or_leaf(const WordTTTBoard& board, bool maximizing_just_moved) const {
    if (board.has_any_valid_word()) {
        return maximizing_just_moved ? 10000 : -10000;
    }
    if (board.get_n_moves() >= WordTTTBoard::SIZE * WordTTTBoard::SIZE) {
        return 0;
    }

    int score = 0;
    const auto& grid = board.get_board_matrix();
    const auto& letters = board.get_candidate_letters();

    for (const auto& line : ALL_LINES) {
        char cells[3] = {
            grid[line.r1][line.c1],
            grid[line.r2][line.c2],
            grid[line.r3][line.c3]
        };

        int filled = (cells[0] != WordTTTBoard::EMPTY_CELL)
                   + (cells[1] != WordTTTBoard::EMPTY_CELL)
                   + (cells[2] != WordTTTBoard::EMPTY_CELL);

        if (filled == 2) {
            int empty_idx = (cells[0] == WordTTTBoard::EMPTY_CELL) ? 0
                          : (cells[1] == WordTTTBoard::EMPTY_CELL) ? 1 : 2;
            int matching_words = 0;
            for (char ch : letters) {
                char trial[3] = {cells[0], cells[1], cells[2]};
                trial[empty_idx] = ch;
                std::string fwd = {trial[0], trial[1], trial[2]};
                std::string bwd = {trial[2], trial[1], trial[0]};
                if (board.is_valid_word(fwd) || board.is_valid_word(bwd)) {
                    ++matching_words;
                }
            }
            int line_bonus = std::min(matching_words, 15) * 12;
            score += maximizing_just_moved ? -line_bonus : line_bonus;
        }
    }

    return score;
}

int WordTTTSmartAI::minimax(WordTTTBoard& board, int depth, int alpha, int beta, bool is_maximizing) {
    if (board.has_any_valid_word()) {
        return is_maximizing ? -10000 - depth * 100 : 10000 + depth * 100;
    }

    if (depth == 0 || board.get_n_moves() >= WordTTTBoard::SIZE * WordTTTBoard::SIZE) {
        return evaluate_terminal_or_leaf(board, !is_maximizing);
    }

    std::vector<bgf::Move<char>> moves = generate_smart_moves(board);
    if (moves.empty()) {
        return 0;
    }

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& mv : moves) {
            if (!board.update_board(mv)) continue;
            int val = minimax(board, depth - 1, alpha, beta, false);
            board.undo_move(mv);

            best = std::max(best, val);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (const auto& mv : moves) {
            if (!board.update_board(mv)) continue;
            int val = minimax(board, depth - 1, alpha, beta, true);
            board.undo_move(mv);

            best = std::min(best, val);
            beta = std::min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> WordTTTSmartAI::choose_move() {
    const bgf::Board<char>* raw_board = get_board_ptr();
    const auto* typed_board = dynamic_cast<const WordTTTBoard*>(raw_board);
    if (typed_board == nullptr) {
        return std::nullopt;
    }

    std::unique_ptr<bgf::Board<char>> cloned_ptr = typed_board->clone();
    auto* sim_board = dynamic_cast<WordTTTBoard*>(cloned_ptr.get());
    if (sim_board == nullptr) {
        return std::nullopt;
    }

    std::vector<bgf::Move<char>> all_moves = sim_board->get_valid_moves('?');
    if (all_moves.empty()) {
        return std::nullopt;
    }

    for (const auto& mv : all_moves) {
        if (!sim_board->update_board(mv)) continue;
        bool wins_now = sim_board->has_any_valid_word();
        sim_board->undo_move(mv);
        if (wins_now) {
            return mv;
        }
    }

    std::vector<bgf::Move<char>> smart_moves = generate_smart_moves(*sim_board);
    int remaining = (WordTTTBoard::SIZE * WordTTTBoard::SIZE) - sim_board->get_n_moves();
    int effective_depth = std::min(max_depth_, remaining);

    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();
    int best_val = std::numeric_limits<int>::min();
    bgf::Move<char> best_move = smart_moves.front();

    for (const auto& mv : smart_moves) {
        if (!sim_board->update_board(mv)) continue;
        int val = minimax(*sim_board, effective_depth - 1, alpha, beta, false);
        sim_board->undo_move(mv);

        if (val > best_val) {
            best_val = val;
            best_move = mv;
        }
        alpha = std::max(alpha, best_val);
    }

    return best_move;
}

} 