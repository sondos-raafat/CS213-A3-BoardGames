#include "Numerical_Game(9).h"
#include<iostream>
#include<limits>
#include<vector>
namespace game 
{
    NumericalBoard:: NumericalBoard() : bgf::Board<int>(size, size, blank) {}
    bool NumericalBoard::is_allowed_symbol_for_turn(int symbol,int move_index)const{
        if (symbol < 1 || symbol > 9){
            return false;
        }
        if (played_numbers.find(symbol) != played_numbers.end()) {
            return false;
        }
        bool is_even_turn = (move_index % 2 == 0);
        bool is_even_number = (symbol % 2 ==0);
        return is_even_turn != is_even_number;
    }
       bool NumericalBoard::line_sums_to_target(int a, int b, int c)const{
        return(a !=blank && b != blank && c != blank ) && ((a + b + c) == target_sum);
       }
       bool NumericalBoard::update_board(const bgf::Move<int>& move) {
        int row = move.get_x();
        int column = move.get_y();
        int value = move.get_symbol();
        if (!in_bounds(row, column)) {
            return false;
        }
        if (board[row][column] != blank) {
            return false;
        }
        if (!is_allowed_symbol_for_turn(value, n_moves)) {
            return false;
        }
        board[row][column] = value;
        played_numbers.insert(value);
        ++n_moves;
        return true;
       }
      bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
        (void)player;
        for (int i = 0; i < size; ++i) {
            if (line_sums_to_target(board[i][0], board[i][1], board[i][2])) {
                return true; 
            }
            if (line_sums_to_target(board[0][i], board[1][i], board[2][i])) {
                return true;
            } 
        }
        if (line_sums_to_target(board[0][0], board[1][1], board[2][2])) {
            return true;
        }
        if (line_sums_to_target(board[0][2], board[1][1], board[2][0])) {
            return true;
       }
        return false;
      }
      bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
        return (n_moves == size * size) && !is_win(player);
      }
     std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
        std::vector<bgf::Move<int>> moves;
        std::vector<int> nums;
        if (is_allowed_symbol_for_turn(symbol, n_moves)) {
            nums.push_back(symbol);
        } else {
            for (int num = 1; num <= 9; ++num) {
                if (is_allowed_symbol_for_turn(num, n_moves)) {
                    nums.push_back(num);
                }
            }
        }

        for (int row = 0; row < size; ++row) {
            for (int column = 0; column < size; ++column) {
                if (board[row][column] == blank) {
                    for (int num : nums) {
                        moves.emplace_back(row, column, num);
                    }
                }
            }
        }
        return moves;
    }

    std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
        std::string name1 = prompt_player_name("Player 1 (Odd: 1,3,5,7,9)");
        bgf::PlayerType type1 = prompt_player_type("Player 1");
        std::string name2 = prompt_player_name("Player 2 (Even: 2,4,6,8)");
        bgf::PlayerType type2 = prompt_player_type("Player 2");

        auto make_player = [](const std::string& name, int default_symbol,
                              bgf::PlayerType type)
            -> std::shared_ptr<bgf::Player<int>> {
          if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
                return std::make_shared<bgf::RandomPlayer<int>>(name, default_symbol);
            }
            return std::make_shared<bgf::Player<int>>(name, default_symbol, type);
        };

        return { make_player(name1, 1, type1), make_player(name2, 2, type2) };
    }

    std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
        int row = 0, column = 0, num = 0;
        std::cout << player.get_name()
                  << " - Enter row (0-2), column (0-2), and number: ";
        while (!(std::cin >> row >> column >> num)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter row (0-2), column (0-2), and number: ";
        }
        return bgf::Move<int>(row, column, num);
    }
}

