#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <vector>

using namespace std;

class WordBoard : public bgf::Board<char> {
private:
    set<string> words;

    void load_words(const string& file_name);
    bool is_word(char a, char b, char c) const;

public:
    explicit WordBoard(const string& file_name = "dic.txt");

    bool any_word_formed() const;

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class WordAI : public bgf::Player<char> {
private:
    int minimax(WordBoard& b, int depth, int max_depth, bool is_max) const;

public:
    WordAI(string name, char symbol);

    optional<bgf::Move<char>> choose_move() override;
};

class WordUI : public bgf::ConsoleUI<char> {
public:
    WordUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};