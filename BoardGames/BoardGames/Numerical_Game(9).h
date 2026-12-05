#pragma once

#include "BoardGame_Framework.h" 
#include <array>
#include <memory>
#include <optional>
#include <set>
#include <vector>
namespace game {
    class NumericalBoard : public bgf::Board<int> {
        private:
        static constexpr int size = 3;
        static constexpr int blank = 0;
        static constexpr int target_sum = 15;
        std::set<int> played_numbers;
        bool is_allowed_symbol_for_turn(int symbol, int move_index)const;
        bool line_sums_to_target(int a, int b,int c) const;
    public: 
    NumericalBoard();
    bool update_board(const bgf:: Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;

    };
    class NumericalConsoleUI : public bgf::ConsoleUI<int> {
        public: 
        NumericalConsoleUI() : bgf::ConsoleUI<int>(3) {};
        std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players()override;
        std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& Player) override;
    

    };

} 