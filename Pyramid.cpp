#include "Pyramid.h"
#include <iostream>

PyramidBoard::PyramidBoard(): bgf::Board<char>(3, 5, ' ')
{
    initialize_board();
}

void PyramidBoard::initialize_board(){
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            board[i][j] = ' ';
        }
    }
}

bool PyramidBoard::is_valid_cell(int row, int col) const
{
    if (!in_bounds(row, col))
        return false;

    if (row == 0)
        return col == 2;

    if (row == 1)
        return col >= 1 && col <= 3;

    if (row == 2)
        return true;

    return false;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    char symbol = move.get_symbol();

    if (!is_valid_cell(x, y))
        return false;

    if (board[x][y] != ' ')
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[x][y] = symbol;

    n_moves++;

    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();

    const int winningLines[7][3][2] = {
        {{1,1}, {1,2}, {1,3}},

        {{2,0}, {2,1}, {2,2}},
        {{2,1}, {2,2}, {2,3}},
        {{2,2}, {2,3}, {2,4}},

        {{0,2}, {1,2}, {2,2}},

        {{0,2}, {1,1}, {2,0}},
        {{0,2}, {1,3}, {2,4}}
    };

    for (const auto& line : winningLines)
    {
        if (board[line[0][0]][line[0][1]] == symbol &&
            board[line[1][0]][line[1][1]] == symbol &&
            board[line[2][0]][line[2][1]] == symbol)
        {
            return true;
        }
    }

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 9;
}

std::vector<bgf::Move<char>>PyramidBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (is_valid_cell(i, j) && board[i][j] == ' ')
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

std::vector<std::vector<char>>PyramidBoard::get_display_matrix() const
{
    return board;
}

PyramidUI::PyramidUI(): bgf::ConsoleUI<char>(3){}

void PyramidUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix
) const
{
    std::cout << "\n";
    for (int row = 0; row < 3; row++)
    {
        int spaces = 2 - row;

        for (int i = 0; i < spaces; i++)
            std::cout << "   ";

        for (int col = 0; col < 5; col++)
        {
            bool valid = false;

            if (row == 0 && col == 2)
                valid = true;

            else if (row == 1 && col >= 1 && col <= 3)
                valid = true;

            else if (row == 2)
                valid = true;

            if (valid)
                std::cout << "[" << matrix[row][col] << "] ";
        }
        std::cout << "\n\n";
    }
}
std::array<std::shared_ptr<bgf::Player<char>>, 2>
PyramidUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++)
    {
        std::string name = prompt_player_name(
            i == 0 ? "Player 1" : "Player 2"
        );

        bgf::PlayerType type = prompt_player_type(name);

        if (type == bgf::PlayerType::RANDOM)
        {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(
                name,
                i == 0 ? 'X' : 'O'
            );
        }
        else
        {
            players[i] = std::make_shared<bgf::Player<char>>(
                name,
                i == 0 ? 'X' : 'O',
                bgf::PlayerType::HUMAN
            );
        }
    }

    return players;
}

std::optional<bgf::Move<char>>PyramidUI::get_human_move(const bgf::Player<char>& player)
{
    int row, col;

    std::cout << player.get_name()
              << " (" << player.get_symbol() << ")"
              << ", enter row and column: ";

    if (!(std::cin >> row >> col))
    {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        return std::nullopt;
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}
