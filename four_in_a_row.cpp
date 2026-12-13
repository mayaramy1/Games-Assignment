#include"four_in_a_row.h"
#include <iostream>
#include<limits>
#include <algorithm>  
#include <cstdlib>     
using namespace bgf;
four_in_a_row::four_in_a_row() : Board<char>(6, 7, ' '){}

    bool four_in_a_row::update_board(const Move<char>& move)  {
        int y = move.get_y();
        char symbol = move.get_symbol();

        if (y < 0 || y > 6 || board[0][y] != ' ') return false;
       for(int i=5 ; i>=0;i--){
        if(board [i][y]==' '){board[i][y]=symbol;
        break;}
       }
        ++n_moves;
        return true;

    }
    

    bool four_in_a_row::is_win(const Player<char>&player) const {
        char symbol=player.get_symbol();
        for(int i =0;i<6;i++){
            for(int j=0;j<7;j++){
                 if(i <= 2 and board[i][j]==symbol 
                    and board[i+1][j]==symbol and board[i+2][j]==symbol and board[i+3][j]==symbol){
                    return true;
                 }
                 if(j <= 3 and board[i][j]==symbol 
                    and board[i][j+1]==symbol and board[i][j+2]==symbol and board[i][j+3]==symbol){
                    return true;
                 }
                 if(i <= 2 and j <= 3 and board[i][j]==symbol
                     and board[i+1][j+1]==symbol and board[i+2][j+2]==symbol and board[i+3][j+3]==symbol){
                    return true;
                 }
                 if(i >= 3 and j <=3 and board[i][j]==symbol and board[i-1][j+1]==symbol and board[i-2][j+2]==symbol and board[i-3][j+3]==symbol){
                    return true;
                 }

            }
        }
        return false;
       
    }

    bool four_in_a_row::is_draw(const Player<char>& player) const {
        return n_moves == 42 && !is_win(player);
    }
    std::vector<Move<char>>four_in_a_row::get_valid_moves(char symbol) const{
        std::vector<Move<char>>moves;
        for(int i=0;i<7;i++){
            if(board[0][i]==' ')moves.emplace_back(0,i,symbol);
        }
        return moves;

    }
    std::array<std::shared_ptr<Player<char>>, 2> four_in_a_row_UI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";

        std::cout << label << " - 1. Human  2. Random  3. Smart AI\n> ";
        int choice;
        std::cin >> choice;

        if (choice == 1) {
            std::string name = prompt_player_name(label);
            players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        }
        else if (choice == 3) {
            players[i] = std::make_shared<Four_in_a_row_AIPlayer>("AI " + std::to_string(i + 1), symbols[i]);
        }
        else {
            players[i] = std::make_shared<RandomPlayer<char>>("Computer " + std::to_string(i + 1), symbols[i]);
        }
    }
    return players;
}

std::optional<Move<char>> four_in_a_row_UI::get_human_move(const Player<char>& player) {
    std::cout << player.get_name() << " places ' "<< player.get_symbol()<< "'. Enter column number : ";

    int y;
    std::cin >> y;
char n =player.get_symbol();
    return Move<char>(0, y,n);
}



std::unique_ptr<Board<char>> four_in_a_row::clone() const {
    return std::make_unique<four_in_a_row>(*this);
}
bool four_in_a_row::undo_move(const Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col > 6) return false;
    for (int row = 0; row < 6; ++row)
        if (board[row][col] != ' ') {
            board[row][col] = ' ';
            --n_moves;
            return true;
        }
    return false;
}

Four_in_a_row_AIPlayer::Four_in_a_row_AIPlayer(std::string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {}

bool Four_in_a_row_AIPlayer::wins_if_played(Board<char>& b, 
    const Move<char>& m, const Player<char>& who) const {
    if (!b.update_board(m)) return false;
    bool result = b.is_win(who);
    b.undo_move(m);
    return result;
}
std::optional<Move<char>> Four_in_a_row_AIPlayer::choose_move() {
    const Board<char>* real = get_board_ptr();
    if (!real) return std::nullopt;

    std::unique_ptr<Board<char>> copy = real->clone();    

    char me  = symbol;
    char opp = (me == 'X') ? 'O' : 'X';
    Player<char> opponent("opponent", opp, PlayerType::HUMAN);   

    std::vector<Move<char>> my_moves = copy->get_valid_moves(me);
    std::stable_sort(my_moves.begin(), my_moves.end(),
        [](const Move<char>& a, const Move<char>& b) {
            return std::abs(a.get_y() - 3) < std::abs(b.get_y() - 3);
        });
    if (my_moves.empty()) return std::nullopt;
    for (const Move<char>& m : my_moves)
        if (wins_if_played(*copy, m, *this))
            return m;
    for (const Move<char>& m : copy->get_valid_moves(opp))
        if (wins_if_played(*copy, m, opponent))
            return Move<char>(0, m.get_y(), me);
    for (const Move<char>& m : my_moves) {
        copy->update_board(m);

        bool safe = true;
        for (const Move<char>& om : copy->get_valid_moves(opp))
            if (wins_if_played(*copy, om, opponent))
                safe = false;

        copy->undo_move(m);
        if (safe) return m;
    }

    return my_moves[0];
}

