#include "pyrmaid_xo.h"
#include <iostream>
#include <limits>
#include <string>

bool pyramidBoard::is_playable_cell(int row, int column) const {
    if (!in_bounds(row, column)) return false;
    if (row == 0) return column == 2;
    if (row == 1) return column >= 1 && column <= 3;
    if (row == 2) return column >= 0 && column <= 4;
    return false;
}

bool pyramidBoard::three_equal(char a, char b, char c) const {
    return (a != blank && a != blocked && a == b && b == c);
}

pyramidBoard::pyramidBoard() : bgf::Board<char>(3, 5, blocked) {
    board[0][2] = blank;
    board[1][1] = blank;
    board[1][2] = blank;
    board[1][3] = blank;
    for (int column = 0; column < 5; column++) {
        board[2][column] = blank;
    }
}

bool pyramidBoard::update_board(const bgf::Move<char>& move) {
    int row = move.get_x();
    int column = move.get_y();
    char symbol = move.get_symbol();
    if (!is_playable_cell(row, column) || board[row][column] != blank) return false;
    board[row][column] = symbol;
    ++n_moves;
    return true;
}

bool pyramidBoard::is_win(const bgf::Player<char>& player) const {
    char target = player.get_symbol();
    if (three_equal(board[1][1], board[1][2], board[1][3]) && board[1][1] == target) return true;
    for (int column = 0; column <= 2; ++column) {
        if (three_equal(board[2][column], board[2][column + 1], board[2][column + 2]) && board[2][column] == target)
            return true;
    }
    if (three_equal(board[0][2], board[1][2], board[2][2]) && board[0][2] == target) return true;
    if (three_equal(board[0][2], board[1][1], board[2][0]) && board[0][2] == target) return true;
    if (three_equal(board[0][2], board[1][3], board[2][4]) && board[0][2] == target) return true;
    return false;
}

bool pyramidBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;
    return n_moves >= 9;
}

std::vector<bgf::Move<char>> pyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (is_playable_cell(row, column) && board[row][column] == blank) {
                moves.push_back(bgf::Move<char>(row, column, symbol));
            }
        }
    }
    return moves;
}

PyramidUI::PyramidUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidUI::setup_players() {
    std::string name1 = prompt_player_name("Player 1(x)");
    bgf::PlayerType type1 = prompt_player_type("Player 1");
    std::string name2 = prompt_player_name("Player 2(o)");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    auto make_player = [](const std::string& name, char symbol, bgf::PlayerType type)
        -> std::shared_ptr<bgf::Player<char>> {
            if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            }
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };
    return { make_player(name1, 'X', type1), make_player(name2, 'O', type2) };
}

std::optional<bgf::Move<char>> PyramidUI::get_human_move(const bgf::Player<char>& player) {
    int row, column;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0-2 for rows, 0-4 for columns): ";
    if (!(std::cin >> row >> column)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(row, column, player.get_symbol());
}
