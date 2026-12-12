#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>
class SUS_Board : public bgf::Board<char> {
    private:
    static constexpr int SIZE = 3;
    static constexpr char EMPTY = '.';

    char p1_symbol;
    char p2_symbol;
    int p1_score = 0;
    int p2_score = 0;

    int count_sus_sequences() const;
    int score_for_symbol(char sym) const;
    int opponent_score_for_symbol(char sym) const;

    public:
    explicit SUS_Board(char first_symbol = 'S', char blank = '.');

    void set_first_symbol(char first_symbol);
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;

    int get_p1_score() const;
    int get_p2_score() const;
    char get_p1_symbol() const;
    char get_p2_symbol() const;
};

class SUS_UI : public bgf::ConsoleUI<char> {
    public:
    SUS_UI();

    char prompt_first_letter();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};