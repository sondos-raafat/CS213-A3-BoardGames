#include "Word_Game.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
using namespace std;

WordBoard::WordBoard(const string& file_name)
    : bgf::Board<char>(3, 3, ' ') {
    load_words(file_name);
}

void WordBoard::load_words(const string& file_name) {
    ifstream in(file_name);
    string w;
    while (in >> w) {
        if (w.size() == 3) {
            string up;
            for (char c : w) {
                up += static_cast<char>(toupper(static_cast<unsigned char>(c)));
            }
            words.insert(up);
        }
    }
}

bool WordBoard::is_word(char a, char b, char c) const {
    if (a == ' ' || b == ' ' || c == ' ') return false;
    string s = { a, b, c };
    return words.count(s) > 0;
}

bool WordBoard::any_word_formed() const {
    for (int i = 0; i < 3; i++) {
        if (is_word(board[i][0], board[i][1], board[i][2])) return true;
        if (is_word(board[0][i], board[1][i], board[2][i])) return true;
    }
    if (is_word(board[0][0], board[1][1], board[2][2])) return true;
    if (is_word(board[0][2], board[1][1], board[2][0])) return true;
    return false;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char ch = static_cast<char>(toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(r, c) || board[r][c] != ' ') return false;
    if (!isalpha(static_cast<unsigned char>(ch))) return false;

    board[r][c] = ch;
    n_moves++;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    if (!in_bounds(r, c) || board[r][c] == ' ') return false;

    board[r][c] = ' ';
    n_moves--;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>&) const {
    return any_word_formed();
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return make_unique<WordBoard>(*this);
}

vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    char ch = isalpha(static_cast<unsigned char>(symbol))
        ? static_cast<char>(toupper(static_cast<unsigned char>(symbol)))
        : 'A';

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == ' ') {
                moves.emplace_back(i, j, ch);
            }
        }
    }
    return moves;
}

// ==================== WordAI ====================

WordAI::WordAI(string name, char symbol)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {
}

int WordAI::minimax(WordBoard& b, int depth, int max_depth, bool is_max) const {
    if (b.any_word_formed()) {
        return is_max ? (-10 + depth) : (10 - depth);
    }
    if (b.get_n_moves() == 9 || depth == max_depth) {
        return 0;
    }

    const char pool[] = { 'E', 'A', 'R', 'T', 'O', 'I', 'N', 'S' };

    if (is_max) {
        int best = numeric_limits<int>::min();
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                if (b.get_cell(r, c) != ' ') continue;
                for (char ch : pool) {
                    bgf::Move<char> m(r, c, ch);
                    b.update_board(m);
                    int val = minimax(b, depth + 1, max_depth, false);
                    b.undo_move(m);
                    best = max(best, val);
                }
            }
        }
        return (best == numeric_limits<int>::min()) ? 0 : best;
    }
    else {
        int best = numeric_limits<int>::max();
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                if (b.get_cell(r, c) != ' ') continue;
                for (char ch : pool) {
                    bgf::Move<char> m(r, c, ch);
                    b.update_board(m);
                    int val = minimax(b, depth + 1, max_depth, true);
                    b.undo_move(m);
                    best = min(best, val);
                }
            }
        }
        return (best == numeric_limits<int>::max()) ? 0 : best;
    }
}

optional<bgf::Move<char>> WordAI::choose_move() {
    const bgf::Board<char>* ptr = get_board_ptr();
    if (!ptr) return nullopt;

    auto copy = ptr->clone();
    auto* sim = dynamic_cast<WordBoard*>(copy.get());
    if (!sim) return nullopt;

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (sim->get_cell(r, c) != ' ') continue;
            for (char ch = 'A'; ch <= 'Z'; ch++) {
                bgf::Move<char> m(r, c, ch);
                sim->update_board(m);
                bool win = sim->any_word_formed();
                sim->undo_move(m);
                if (win) return m;
            }
        }
    }

    const char pool[] = { 'E', 'A', 'R', 'T', 'O', 'I', 'N', 'S', 'L', 'C' };
    int best_val = numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move;

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (sim->get_cell(r, c) != ' ') continue;
            for (char ch : pool) {
                bgf::Move<char> m(r, c, ch);
                sim->update_board(m);
                int val = minimax(*sim, 0, 2, false);
                sim->undo_move(m);
                if (!best_move || val > best_val) {
                    best_val = val;
                    best_move = m;
                }
            }
        }
    }

    if (best_move) return best_move;
    auto fallback = sim->get_valid_moves('A');
    return fallback.empty() ? nullopt : optional<bgf::Move<char>>(fallback[0]);
}

// ==================== WordUI ====================

WordUI::WordUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> WordUI::setup_players() {
    auto make_p = [this](const string& label, char sym) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM) {
            return make_shared<bgf::RandomPlayer<char>>(name, sym);
        }
        if (type == bgf::PlayerType::AI) {
            return make_shared<WordAI>(name, sym);
        }
        return make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
        };

    return { make_p("Player 1", 'A'), make_p("Player 2", 'B') };
}

optional<bgf::Move<char>> WordUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    char ch;
    cout << "\n" << player.get_name() << ", enter row (0-2), col (0-2), and letter: ";
    while (!(cin >> r >> c >> ch) || r < 0 || r > 2 || c < 0 || c > 2 ||
        !isalpha(static_cast<unsigned char>(ch))) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Try again (row col letter): ";
    }
    return bgf::Move<char>(r, c, static_cast<char>(toupper(static_cast<unsigned char>(ch))));
}