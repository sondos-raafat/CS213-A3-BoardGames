#pragma once
#include "BoardGame_Framework.h"
#include <deque>
namespace games {
    class InfinityBoard : public bgf::Board<char> {
        static constexpr int N = 3;
        static constexpr char BLANK = ' ';
        static constexpr std::size_t MAX_MOVES = 6;

        std::deque<std::pair<int, int>> order;
        bool line_win(char sym) const;

        public:
        InfinityBoard();
        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    };
    class InfinityConsoleUI : public bgf::ConsoleUI<char> {
        public:
        InfinityConsoleUI() : bgf::ConsoleUI<char>(1) {}
        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    };
}

