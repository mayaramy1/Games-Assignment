#include "sus_board.h"
#include <iostream>
#include <limits>

using namespace bgf;
SUSBoard::SUSBoard() : Board<char>(3, 3, ' ') {
    for (int i = 0; i < 3; ++i) {
     for(int j=0;j<3;j++){
        mp[std::make_pair(i,j)]='N'; 
      }
}
}
    bool SUSBoard::update_board(const Move<char>& move) {
int x=move.get_x();
int y=move.get_y();
char c=move.get_symbol();
if(!in_bounds(x,y)||board[x][y]!=' ' ) return false;
if(c!='S' and c!='U')return false;
board[x][y]=c;
int who=n_moves%2;
for(int i=0;i<3;i++){

if(board[i][0]=='S' and board[i][1]=='U' and board[i][2]=='S'){
if(mp[std::make_pair(i,0)]=='N' or mp[std::make_pair(i,1)]=='N' or mp[std::make_pair(i,2)]=='N'){
    mp.insert_or_assign({i,0}, 'U');
    mp.insert_or_assign({i,1}, 'U');
    mp.insert_or_assign({i,2}, 'U');
   
    ++scores[who];
}
}

if(board[0][i]=='S' and board[1][i]=='U' and board[2][i]=='S'){
if(mp[std::make_pair(0,i)]=='N' or mp[std::make_pair(1,i)]=='N' or mp[std::make_pair(2,i)]=='N'){
    mp.insert_or_assign({0,i}, 'U');
    mp.insert_or_assign({1,i}, 'U');
    mp.insert_or_assign({2,i}, 'U');
   
    ++scores[who];
}
}

    }


if(board[0][0]=='S' and board[1][1]=='U' and board[2][2]=='S'){
if(mp[std::make_pair(0,0)]=='N' or mp[std::make_pair(1,1)]=='N' or mp[std::make_pair(2,2)]=='N'){
    mp.insert_or_assign({0,0}, 'U');
    mp.insert_or_assign({1,1}, 'U');
    mp.insert_or_assign({2,2}, 'U');
   
    ++scores[who];
}
}

if(board[0][2]=='S' and board[1][1]=='U' and board[2][0]=='S'){
if(mp[std::make_pair(0,2)]=='N' or mp[std::make_pair(1,1)]=='N' or mp[std::make_pair(2,0)]=='N'){
    mp.insert_or_assign({0,2}, 'U');
    mp.insert_or_assign({1,1}, 'U');
    mp.insert_or_assign({2,0}, 'U');
   
    ++scores[who];
}
}
++n_moves;
return true;
    }

    bool SUSBoard::is_win(const Player<char>& player) const {
    if (n_moves != 9) return false;
    int me  = (player.get_symbol() == 'S') ? 0 : 1; 
    return scores[me] > scores[1 - me];
}

bool SUSBoard::is_lose(const Player<char>& player) const {
    if (n_moves != 9) return false;
    int me  = (player.get_symbol() == 'S') ? 0 : 1;
    return scores[me] < scores[1 - me];
}

bool SUSBoard::is_draw(const Player<char>& player) const {
    return n_moves == 9 && scores[0] == scores[1];
}
std::vector<Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == ' ')
                moves.emplace_back(i, j, symbol);
    return moves;
}
std::array<std::shared_ptr<Player<char>>, 2> SUSUI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;
    const char symbols[2] = { 'S', 'U' };      // Player 1 always places S, Player 2 always places U

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player "+std::to_string(i + 1) +" (" + symbols[i] + ")";

        std::cout << label << " - 1. Human  2. Random  3.AI\n> ";
        int choice;
        std::cin >> choice;

        if (choice == 1) {
            std::string name = prompt_player_name(label);
            players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        } 
        
        else if(choice==2) {
            players[i] = std::make_shared<RandomPlayer<char>>("Computer " + std::to_string(i + 1), symbols[i]);
        }
        else{
            players[i] = std::make_shared<SUSAIPlayer>("AI " + std::to_string(i + 1), symbols[i]);
        }
    }
    return players;
}

std::optional<Move<char>> SUSUI::get_human_move(const Player<char>& player) {
    std::cout << player.get_name() << " places ' "<< player.get_symbol()<< "'. Enter row column: ";

    int x, y;
    std::cin >> x >> y;
char n =player.get_symbol();
    return Move<char>(x, y,n);
}
std::unique_ptr<Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

int SUSBoard::get_score(int player_index) const {
    return scores[player_index];
}
SUSAIPlayer::SUSAIPlayer(std::string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {}

int SUSAIPlayer::score_of(const Board<char>& b, char letter) const {
    const SUSBoard* sus = dynamic_cast<const SUSBoard*>(&b);
    if (!sus) return 0;
    return sus->get_score(letter == 'S' ? 0 : 1);
}

std::optional<Move<char>> SUSAIPlayer::choose_move() {
    const Board<char>* real = get_board_ptr();
    if (!real) return std::nullopt;

    char me  = symbol;
    char opp = (me == 'S') ? 'U' : 'S';

    std::vector<Move<char>> moves = real->get_valid_moves(me);
    if (moves.empty()) return std::nullopt;

    int my_before = score_of(*real, me);
    Move<char> best = moves[0];
    int best_value = -1000;

    for (const Move<char>& m : moves) {
        auto after_me = real->clone();
        after_me->update_board(m);
        int gain = score_of(*after_me, me) - my_before;

        int opp_before = score_of(*after_me, opp);
        int opp_best = 0;
        for (const Move<char>& om : after_me->get_valid_moves(opp)) {
            auto after_opp = after_me->clone();
            after_opp->update_board(om);
            int opp_gain = score_of(*after_opp, opp) - opp_before;
            if (opp_gain > opp_best) opp_best = opp_gain;
        }
        int value = gain - opp_best;
        if (value > best_value) {
            best_value = value;
            best = m;
        }
    }
    return best;
}

