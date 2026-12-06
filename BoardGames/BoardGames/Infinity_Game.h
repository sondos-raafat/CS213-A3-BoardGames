#pragma once
#include "BoardGame_Framework.h"
#include <deque>
namespace games {

    // The board for Infinity Tic-Tac-Toe.
    // It is a normal 3x3 board, but only the last 6 moves stay on the board.
    class InfinityBoard : public bgf::Board<char> {
        static constexpr int N = 3;               // board size (3x3)
        static constexpr char BLANK = ' ';        // symbol for an empty cell
        static constexpr std::size_t MAX_MOVES = 6; // max marks allowed on the board

        // Remembers the order of the moves (oldest move is at the front)
        std::deque<std::pair<int, int>> order;

        // Checks if a symbol has 3 in a row (row, column, or diagonal)
        bool line_win(char sym) const;

        public:
        InfinityBoard();

        // Places a move on the board and removes the oldest move if needed
        bool update_board(const bgf::Move<char>& move) override;

        // Returns true if the player has 3 in a row
        bool is_win(const bgf::Player<char>& player) const override;

        // The game never ends in a draw
        bool is_draw(const bgf::Player<char>& player) const override;

        // Returns all empty cells as possible moves
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    };

    // Console interface (input/output) for the Infinity game
    class InfinityConsoleUI : public bgf::ConsoleUI<char> {
        public:
        InfinityConsoleUI() : bgf::ConsoleUI<char>(1) {}

        // Asks for the names and types of the two players
        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;

        // Reads the row and column from a human player
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    };
}
