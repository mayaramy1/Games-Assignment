#include "FourByFour.h"

FourByFourBoard::FourByFourBoard(): bgf::Board<char>(4, 4, ' '){
    initialize_board();
}
void FourByFourBoard::initialize_board()
{
    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';
    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}


bool FourByFourBoard::update_board(const bgf::Move<char>& move)
{
    if (!move.has_origin())
        return false;

    int to_x = move.get_x();
    int to_y = move.get_y();
    auto origin = move.get_origin();
    int from_x = origin->first;
    int from_y = origin->second;
    char symbol = move.get_symbol();

    if (!in_bounds(from_x, from_y) ||
        !in_bounds(to_x, to_y))
        return false;

    if (board[from_x][from_y] != symbol)
        return false;

    if (board[to_x][to_y] != ' ')
        return false;

    int rowDifference = to_x - from_x;
    int colDifference = to_y - from_y;

    if ((rowDifference == 1 || rowDifference == -1) &&
        colDifference == 0)
    {

    }
    else if ((colDifference == 1 || colDifference == -1) &&
            rowDifference == 0)
    {

    }
    else
    {
        return false;
    }

    board[from_x][from_y] = ' ';
    board[to_x][to_y] = symbol;

    n_moves++;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const{
    char symbol = player.get_symbol();

    int dx[] = { 0, 1, 1, 1 };
    int dy[] = { 1, 0, 1, -1 };

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            for (int d = 0; d < 4; d++)
            {
                int end_x = i + 2 * dx[d];
                int end_y = j + 2 * dy[d];

                if (!in_bounds(end_x, end_y))
                    continue;

                if (board[i][j] == symbol &&
                    board[i + dx[d]][j + dy[d]] == symbol &&
                    board[end_x][end_y] == symbol)
                {
                    return true;
                }
            }
        }
    }

    return false;
}

bool FourByFourBoard::is_draw(
    const bgf::Player<char>& player) const
{
    return false;
}

std::vector<bgf::Move<char>>
FourByFourBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    int dx[] = { -1, 1, 0, 0 };
    int dy[] = { 0, 0, -1, 1 };

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (board[i][j] != symbol)
                continue;

            for (int d = 0; d < 4; d++)
            {
                int new_x = i + dx[d];
                int new_y = j + dy[d];

                if (in_bounds(new_x, new_y) &&
                    board[new_x][new_y] == ' ')
                {
                    moves.emplace_back(
                        new_x, new_y, symbol, i, j
                    );
                }
            }
        }
    }

    return moves;
}

FourByFourUI::FourByFourUI(): bgf::ConsoleUI<char>(3){}


std::array<std::shared_ptr<bgf::Player<char>>, 2>FourByFourUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    std::string name;
    bgf::PlayerType type;

    name = prompt_player_name("Player 1");
    type = prompt_player_type("Player 1");

    if (type == bgf::PlayerType::RANDOM)
    {
        players[0] = std::make_shared<bgf::RandomPlayer<char>>( name, 'X');
    }
    else
    {
        players[0] = std::make_shared<bgf::Player<char>>( name, 'X', bgf::PlayerType::HUMAN);
    }

    name = prompt_player_name("Player 2");
    type = prompt_player_type("Player 2");

    if (type == bgf::PlayerType::RANDOM)
    {
        players[1] = std::make_shared<bgf::RandomPlayer<char>>(name, 'O');
    }
    else
    {
        players[1] = std::make_shared<bgf::Player<char>>(name, 'O', bgf::PlayerType::HUMAN);
    }

    return players;
}

std::optional<bgf::Move<char>>FourByFourUI::get_human_move(const bgf::Player<char>& player)
{
    int from_x, from_y;
    int to_x, to_y;

    std::cout << "\n" << player.get_name()<< " (" << player.get_symbol() << ")\n";

    std::cout << "Enter starting position (row column): ";
    std::cin >> from_x >> from_y;

    std::cout << "Enter destination position (row column): ";
    std::cin >> to_x >> to_y;

    return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}
