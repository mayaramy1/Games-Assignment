#include "FiveByFive_Game.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iostream>
#include <limits>
#include <utility>

namespace games5x5 {

namespace {

struct Line3 {
    int r1, c1, r2, c2, r3, c3;
};

const std::vector<Line3>& get_all_lines() {
    static const std::vector<Line3> lines = []() {
        std::vector<Line3> result;
        result.reserve(48);

        for (int r = 0; r < FiveByFiveBoard::SIZE; ++r) {
            for (int c = 0; c <= FiveByFiveBoard::SIZE - 3; ++c) {
                result.push_back({r, c, r, c + 1, r, c + 2});
            }
        }

        for (int c = 0; c < FiveByFiveBoard::SIZE; ++c) {
            for (int r = 0; r <= FiveByFiveBoard::SIZE - 3; ++r) {
                result.push_back({r, c, r + 1, c, r + 2, c});
            }
        }

        for (int start_r = 0; start_r <= FiveByFiveBoard::SIZE - 3; ++start_r) {
            for (int start_c = 0; start_c <= FiveByFiveBoard::SIZE - 3; ++start_c) {
                if (start_r == 0 || start_c == 0) {
                    int r = start_r, c = start_c;
                    while (r + 2 < FiveByFiveBoard::SIZE && c + 2 < FiveByFiveBoard::SIZE) {
                        result.push_back({r, c, r + 1, c + 1, r + 2, c + 2});
                        ++r;
                        ++c;
                    }
                }
            }
        }

        for (int start_r = 0; start_r <= FiveByFiveBoard::SIZE - 3; ++start_r) {
            for (int start_c = 2; start_c < FiveByFiveBoard::SIZE; ++start_c) {
                if (start_r == 0 || start_c == FiveByFiveBoard::SIZE - 1) {
                    int r = start_r, c = start_c;
                    while (r + 2 < FiveByFiveBoard::SIZE && c - 2 >= 0) {
                        result.push_back({r, c, r + 1, c - 1, r + 2, c - 2});
                        ++r;
                        --c;
                    }
                }
            }
        }

        return result;
    }();
    return lines;
}

void order_moves_tactically(const FiveByFiveBoard& board,
                            std::vector<bgf::Move<char>>& moves,
                            char active_sym,
                            char opp_sym) {
    const auto& grid = board.get_board_matrix();
    std::vector<std::pair<int, bgf::Move<char>>> scored;
    scored.reserve(moves.size());

    for (const auto& mv : moves) {
        int r = mv.get_x();
        int c = mv.get_y();
        int priority = 4 - (std::abs(r - 2) + std::abs(c - 2));

        for (const auto& line : get_all_lines()) {
            bool on_line = (line.r1 == r && line.c1 == c)
                        || (line.r2 == r && line.c2 == c)
                        || (line.r3 == r && line.c3 == c);
            if (!on_line) continue;

            char cells[3] = {
                grid[line.r1][line.c1],
                grid[line.r2][line.c2],
                grid[line.r3][line.c3]
            };
            int my_c = 0, opp_c = 0;
            for (char ch : cells) {
                if (ch == active_sym) ++my_c;
                else if (ch == opp_sym) ++opp_c;
            }
            if (my_c == 2 && opp_c == 0) priority += 100;      
            else if (opp_c == 2 && my_c == 0) priority += 80; 
            else if (my_c == 1 && opp_c == 0) priority += 10;  
        }

        scored.emplace_back(priority, mv);
    }

    std::sort(scored.begin(), scored.end(), [](const auto& a, const auto& b) {
        return a.first > b.first;
    });

    for (size_t i = 0; i < scored.size(); ++i) {
        moves[i] = scored[i].second;
    }
}

} 

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(SIZE, SIZE, EMPTY_CELL) {
    n_moves = 0;
}

char FiveByFiveBoard::normalize_symbol(char sym) {
    return static_cast<char>(std::toupper(static_cast<unsigned char>(sym)));
}

bool FiveByFiveBoard::is_empty_cell(int r, int c) const {
    return board[r][c] == EMPTY_CELL;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    if (n_moves >= MAX_MOVES) {
        return false;
    }

    int r = move.get_x();
    int c = move.get_y();
    if (!in_bounds(r, c) || !is_empty_cell(r, c)) {
        return false;
    }

    char sym = normalize_symbol(move.get_symbol());
    if (sym != 'X' && sym != 'O') {
        return false;
    }

    if (n_moves == 0) {
        p1_symbol_ = sym;
        p2_symbol_ = (sym == 'X') ? 'O' : 'X';
    }

    board[r][c] = sym;
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    if (!in_bounds(r, c) || is_empty_cell(r, c) || n_moves <= 0) {
        return false;
    }

    board[r][c] = EMPTY_CELL;
    --n_moves;
    if (n_moves == 0) {
        p1_symbol_ = 'X';
        p2_symbol_ = 'O';
    }
    return true;
}

int FiveByFiveBoard::count_three_in_a_row(char symbol) const {
    char target = normalize_symbol(symbol);
    int count = 0;
    for (const auto& line : get_all_lines()) {
        if (board[line.r1][line.c1] == target &&
            board[line.r2][line.c2] == target &&
            board[line.r3][line.c3] == target) {
            ++count;
        }
    }
    return count;
}

int FiveByFiveBoard::evaluate_board(char maximizing_symbol, char minimizing_symbol) const {
    char max_s = normalize_symbol(maximizing_symbol);
    char min_s = normalize_symbol(minimizing_symbol);

    int max_threes = count_three_in_a_row(max_s);
    int min_threes = count_three_in_a_row(min_s);

    if (n_moves >= MAX_MOVES) {
        if (max_threes > min_threes) return 100000 + (max_threes - min_threes) * 1000;
        if (min_threes > max_threes) return -100000 - (min_threes - max_threes) * 1000;
        return 0;
    }

    int max_twos = 0;
    int min_twos = 0;
    int center_bonus = 0;

    for (const auto& line : get_all_lines()) {
        char cells[3] = {
            board[line.r1][line.c1],
            board[line.r2][line.c2],
            board[line.r3][line.c3]
        };

        int max_c = 0, min_c = 0, empty_c = 0;
        for (char ch : cells) {
            if (ch == max_s) ++max_c;
            else if (ch == min_s) ++min_c;
            else if (ch == EMPTY_CELL) ++empty_c;
        }

        if (max_c == 2 && empty_c == 1) ++max_twos;
        if (min_c == 2 && empty_c == 1) ++min_twos;
    }

    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            int dist = std::abs(r - 2) + std::abs(c - 2);
            int weight = 4 - dist;
            if (board[r][c] == max_s) center_bonus += weight;
            else if (board[r][c] == min_s) center_bonus -= weight;
        }
    }

    return (max_threes - min_threes) * 1000 +
           (max_twos - min_twos) * 50 +
           center_bonus * 5;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) {
        return false;
    }
    char me = normalize_symbol(player.get_symbol());
    char opp = (me == p1_symbol_) ? p2_symbol_ : p1_symbol_;
    return count_three_in_a_row(me) > count_three_in_a_row(opp);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) {
        return false;
    }
    char me = normalize_symbol(player.get_symbol());
    char opp = (me == p1_symbol_) ? p2_symbol_ : p1_symbol_;
    return count_three_in_a_row(me) < count_three_in_a_row(opp);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    if (n_moves < MAX_MOVES) {
        return false;
    }
    return count_three_in_a_row(p1_symbol_) == count_three_in_a_row(p2_symbol_);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= MAX_MOVES) {
        return moves;
    }

    char sym = normalize_symbol(symbol);
    moves.reserve(static_cast<size_t>(SIZE * SIZE - n_moves));

    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (is_empty_cell(r, c)) {
                moves.emplace_back(r, c, sym);
            }
        }
    }
    return moves;
}

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = {'X', 'O'};

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType ptype = prompt_player_type(label);

        if (ptype == bgf::PlayerType::HUMAN) {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        } else if (ptype == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        } else {
            char opp = symbols[1 - i];
            players[i] = std::make_shared<FiveByFiveSmartAI>(name, symbols[i], opp, 4);
        }
    }

    return players;
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r = -1, c = -1;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column [0.." << (FiveByFiveBoard::SIZE - 1) << "]: ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}

FiveByFiveSmartAI::FiveByFiveSmartAI(std::string name, char symbol, char opponent_symbol, int max_depth)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI),
      opponent_symbol_(static_cast<char>(std::toupper(static_cast<unsigned char>(opponent_symbol)))),
      max_depth_(std::max(1, max_depth)) {}

int FiveByFiveSmartAI::minimax(FiveByFiveBoard& board, int depth, int alpha, int beta, bool is_maximizing) {
    if (depth == 0 || board.get_n_moves() >= FiveByFiveBoard::MAX_MOVES) {
        return board.evaluate_board(get_symbol(), opponent_symbol_);
    }

    char active_sym = is_maximizing ? get_symbol() : opponent_symbol_;
    char opp_sym = is_maximizing ? opponent_symbol_ : get_symbol();
    std::vector<bgf::Move<char>> moves = board.get_valid_moves(active_sym);
    if (moves.empty()) {
        return board.evaluate_board(get_symbol(), opponent_symbol_);
    }

    order_moves_tactically(board, moves, active_sym, opp_sym);

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& mv : moves) {
            if (!board.update_board(mv)) continue;
            int score = minimax(board, depth - 1, alpha, beta, false);
            board.undo_move(mv);

            best_score = std::max(best_score, score);
            alpha = std::max(alpha, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    } else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& mv : moves) {
            if (!board.update_board(mv)) continue;
            int score = minimax(board, depth - 1, alpha, beta, true);
            board.undo_move(mv);

            best_score = std::min(best_score, score);
            beta = std::min(beta, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> FiveByFiveSmartAI::choose_move() {
    const bgf::Board<char>* raw_board = get_board_ptr();
    const auto* typed_board = dynamic_cast<const FiveByFiveBoard*>(raw_board);
    if (typed_board == nullptr) {
        return std::nullopt;
    }

    std::unique_ptr<bgf::Board<char>> cloned_ptr = typed_board->clone();
    auto* sim_board = dynamic_cast<FiveByFiveBoard*>(cloned_ptr.get());
    if (sim_board == nullptr) {
        return std::nullopt;
    }

    std::vector<bgf::Move<char>> moves = sim_board->get_valid_moves(get_symbol());
    if (moves.empty()) {
        return std::nullopt;
    }

    order_moves_tactically(*sim_board, moves, get_symbol(), opponent_symbol_);

    int remaining = FiveByFiveBoard::MAX_MOVES - sim_board->get_n_moves();
    int effective_depth = std::min(max_depth_, remaining);

    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();
    int best_val = std::numeric_limits<int>::min();
    bgf::Move<char> best_move = moves.front();

    for (const auto& mv : moves) {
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