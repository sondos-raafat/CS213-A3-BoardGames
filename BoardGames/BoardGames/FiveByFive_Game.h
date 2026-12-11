#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
using namespace std;

class FiveBoard : public bgf::Board<char> {
public:
    FiveBoard();

    int count_three(char sym) const;

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FiveAI : public bgf::Player<char> {
private:
    char other_sym() const;
    int minimax(FiveBoard& b, int depth, int max_depth, bool is_max) const;

public:
    FiveAI(string name, char symbol);

    optional<bgf::Move<char>> choose_move() override;
};

class FiveUI : public bgf::ConsoleUI<char> {
public:
    FiveUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};