#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class fourbyfourBoard : public bgf::Board<char> {
    private:
    static constexpr char blank = ' ';
    bool three_equal(char a, char b, char c) const;
    bool is_adjacent_orthogonal(int from_row, int from_column, int to_row, int to_column) const;
     
public:
fourbyfourBoard();
bool update_board(const bgf::Move<char>& move) override;
bool is_win(const bgf::Player<char>& player) const override;
bool is_draw(const bgf::Player<char>& player) const override;
std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class fourbyfourUI : public bgf::ConsoleUI<char> {
    public:
    fourbyfourUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& playr) override;
};
