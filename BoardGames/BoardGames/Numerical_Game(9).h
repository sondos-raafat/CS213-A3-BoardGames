#pragma once

#include "BoardGame_Framework.h" 
#include <array>
#include <memory>
#include <optional>
#include <set>
#include <vector>
namespace game {

    // The board for Numerical Tic-Tac-Toe.
    // Players place numbers 1-9 and try to make a line that sums to 15.
    class NumericalBoard : public bgf::Board<int> {
        private:
        static constexpr int size = 3;        // board size (3x3)
        static constexpr int blank = 0;       // value of an empty cell
        static constexpr int target_sum = 15; // the sum needed to win

        // Numbers that were already used (each number can be used only once)
        std::set<int> played_numbers;

        // Checks if the number is allowed in this turn
        // (unused, between 1-9, odd on odd turns / even on even turns)
        bool is_allowed_symbol_for_turn(int symbol, int move_index)const;

        // Checks if three numbers are filled and their sum is 15
        bool line_sums_to_target(int a, int b,int c) const;
    public: 
    NumericalBoard();

    // Places a number on the board if the move is valid
    bool update_board(const bgf:: Move<int>& move) override;

    // Returns true if any line sums to 15
    bool is_win(const bgf::Player<int>& player) const override;

    // Returns true if the board is full and nobody won
    bool is_draw(const bgf::Player<int>& player) const override;

    // Returns all valid moves (empty cells with allowed numbers)
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;

    };

    // Console interface (input/output) for the Numerical game
    class NumericalConsoleUI : public bgf::ConsoleUI<int> {
        public: 
        NumericalConsoleUI() : bgf::ConsoleUI<int>(3) {};

        // Asks for the names and types of the two players
        std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players()override;

        // Reads row, column, and number from a human player
        std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& Player) override;
    

    };

} 
