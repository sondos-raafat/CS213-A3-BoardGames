#include "fourbyfour_xo.h"
#include <cmath>
#include <iostream>
#include <limits>
#include <string>
 
bool fourbyfourBoard::three_equal(char a, char b, char c) const {
    return (a != blank && a == b && b == c);
}
bool fourbyfourBoard::is_adjacent_orthogonal(int from_row, int from_column, int to_row, int to_column) const {
    if (!in_bounds(from_row, from_column) || !in_bounds(to_row, to_column)) return false;
    int steps = std::abs(to_row - from_row) + std::abs(to_column - from_column);
    return steps == 1;
}
fourbyfourBoard::fourbyfourBoard() : bgf::Board<char>(4, 4, blank) {
    board[0][0] = 'x', board[0][1] = 'o', board[0][2] = 'x', board[0][3] = 'o';
    board[3][0] = 'o', board[3][1] = 'x', board[3][2] = 'o', board[3][3] = 'x';
}
   
bool fourbyfourBoard::update_board(const bgf::Move<char>& move) {
    auto origin = move.get_origin();
    if (!origin.has_value()) return false;
    int from_row = origin->first;
    int from_column = origin->second;
    int to_row = move.get_x();
    int to_column = move.get_y();
    char symbol = move.get_symbol();

    if (!is_adjacent_orthogonal(from_row, from_column, to_row, to_column)) return false;
    if (board[from_row][from_column] != symbol) return false;
    if (board[to_row][to_column] != blank) return false;
    
    board[to_row][to_column] = symbol;
    board[from_row][from_column] = blank;
    ++n_moves;
    return true;
}
bool fourbyfourBoard::is_win(const bgf::Player<char>& player) const {
    char target = player.get_symbol();

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column <= columns - 3; ++column) {
            if (three_equal(board[row][column], board[row][column + 1], board[row][column + 2]) && board[row][column] == target) {
                return true;
            }
        }
            }
            for (int column = 0; column < columns; ++column) {
                for (int row = 0; row <= rows - 3; ++row) {
                    if (three_equal(board[row][column], board[row + 1][column], board[row + 2][column]) && board[row][column] == target) {
                        return true;
                    }
                }
            }
            for (int row =0; row<= rows - 3; ++row) {
                for (int column = 0; column <= columns - 3; ++column) {
                    if (three_equal(board[row][column], board[row + 1][column + 1], board[row + 2][column + 2]) && board[row][column] == target) {
                        return true;
                    }
                }
            }
            for (int row = 0; row<=rows - 3; ++row) {
                for (int column = 2; column < columns; ++column) {
                    if (three_equal(board[row][column], board[row + 1][column - 1], board[row + 2][column - 2]) && board[row][column] == target) {
                        return true;
                    }
                }
            }
            return false;
        }
        bool fourbyfourBoard::is_draw(const bgf::Player<char> & player) const {
            if (is_win(player)) return false;
            return get_valid_moves(player.get_symbol()).empty() || n_moves >= 100;
        }
        std::vector<bgf::Move<char>> fourbyfourBoard::get_valid_moves(char symbol) const {
            std::vector<bgf::Move<char>>moves;
            static constexpr int dr[4] = { -1, 1, 0, 0 };
            static constexpr int dc[4] = { 0, 0, -1, 1 };

            for (int row = 0; row < rows; ++row) {
                for (int column = 0; column < columns; ++column) {
                    if (board[row][column] != symbol) continue;
                    for (int d = 0; d < 4; ++d) {
                        int new_row = row + dr[d];
                        int new_column = column + dc[d];
                        if (in_bounds(new_row, new_column) && board[new_row][new_column] == blank) {
                            moves.push_back(bgf::Move<char>(new_row, new_column, row, column, symbol));
                        }
                    }
                }
            }
            return moves;
        }
        fourbyfourUI::fourbyfourUI() : bgf::ConsoleUI<char>(3) {}
        std::array<std::shared_ptr<bgf::Player<char>>, 2> fourbyfourUI::setup_players() {
            std::string name1 = prompt_player_name("Player 1 (X)");
            bgf::PlayerType type1 = prompt_player_type("Player 1");
            std::string name2 = prompt_player_name("Player 2 (O)");
            bgf::PlayerType type2 = prompt_player_type("Player 2");
            auto make_player = [](const std::string& name, char symbol, bgf::PlayerType type)
                    -> std::shared_ptr<bgf::Player<char>> {
                    if (type == bgf::PlayerType::RANDOM) {
                        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
                    }
                    return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
                 };
            return { make_player(name1, 'x', type1), make_player(name2, 'o', type2) };
            }
            std::optional<bgf::Move<char>> fourbyfourUI::get_human_move(const bgf::Player<char>& player) {
                int from_row, from_column, to_row, to_column;
                std::cout << player.get_name() << " (" << player.get_symbol()
                          << "), enter from_row, from_column, to_row, to_column (0-3): ";
                if (!(std::cin >> from_row >> from_column >> to_row >> to_column)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    return std::nullopt;
                }
                return bgf::Move<char>(to_row, to_column, from_row, from_column, player.get_symbol());
                
            }
            