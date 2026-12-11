#include "FiveByFive_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

using namespace std;

FiveBoard::FiveBoard() : bgf::Board<char>(5, 5, ' ') {}

int FiveBoard::count_three(char sym) const {
    int cnt = 0;

    for (int r = 0; r < 5; r++) {
        for (int c = 0; c <= 2; c++) {
            if (board[r][c] == sym && board[r][c + 1] == sym && board[r][c + 2] == sym) cnt++;
        }
    }

    for (int c = 0; c < 5; c++) {
        for (int r = 0; r <= 2; r++) {
            if (board[r][c] == sym && board[r + 1][c] == sym && board[r + 2][c] == sym) cnt++;
        }
    }

    for (int r = 0; r <= 2; r++) {
        for (int c = 0; c <= 2; c++) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym) cnt++;
        }
    }

    for (int r = 2; r < 5; r++) {
        for (int c = 0; c <= 2; c++) {
            if (board[r][c] == sym && board[r - 1][c + 1] == sym && board[r - 2][c + 2] == sym) cnt++;
        }
    }

    return cnt;
}

bool FiveBoard::update_board(const bgf::Move<char>& move) {
    if (n_moves >= 24) return false;

    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(r, c) || board[r][c] != ' ') return false;

    board[r][c] = sym;
    n_moves++;
    return true;
}

bool FiveBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (!in_bounds(r, c) || board[r][c] == ' ') return false;

    board[r][c] = ' ';
    n_moves--;
    return true;
}

bool FiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_three(me) > count_three(opp);
}

bool FiveBoard::is_draw(const bgf::Player<char>&) const {
    if (n_moves < 24) return false;
    return count_three('X') == count_three('O');
}

unique_ptr<bgf::Board<char>> FiveBoard::clone() const {
    return make_unique<FiveBoard>(*this);
}

vector<bgf::Move<char>> FiveBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    if (n_moves >= 24) return moves;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == ' ') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== FiveAI ====================

FiveAI::FiveAI(string name, char symbol)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {
}

char FiveAI::other_sym() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int FiveAI::minimax(FiveBoard& b, int depth, int max_depth, bool is_max) const {
    if (b.get_n_moves() >= 24 || depth == max_depth) {
        return b.count_three(symbol) - b.count_three(other_sym());
    }

    if (is_max) {
        int best = numeric_limits<int>::min();
        for (const auto& m : b.get_valid_moves(symbol)) {
            b.update_board(m);
            best = max(best, minimax(b, depth + 1, max_depth, false));
            b.undo_move(m);
        }
        return (best == numeric_limits<int>::min()) ? (b.count_three(symbol) - b.count_three(other_sym())) : best;
    }
    else {
        int best = numeric_limits<int>::max();
        for (const auto& m : b.get_valid_moves(other_sym())) {
            b.update_board(m);
            best = min(best, minimax(b, depth + 1, max_depth, true));
            b.undo_move(m);
        }
        return (best == numeric_limits<int>::max()) ? (b.count_three(symbol) - b.count_three(other_sym())) : best;
    }
}

optional<bgf::Move<char>> FiveAI::choose_move() {
    const bgf::Board<char>* ptr = get_board_ptr();
    if (!ptr) return nullopt;

    auto copy = ptr->clone();
    auto* sim = dynamic_cast<FiveBoard*>(copy.get());
    if (!sim) return nullopt;

    auto moves = sim->get_valid_moves(symbol);
    if (moves.empty()) return nullopt;

    int best_val = numeric_limits<int>::min();
    bgf::Move<char> best_move = moves[0];

    for (const auto& m : moves) {
        sim->update_board(m);
        int val = minimax(*sim, 0, 2, false);
        sim->undo_move(m);
        if (val > best_val) {
            best_val = val;
            best_move = m;
        }
    }
    return best_move;
}

// ==================== FiveUI ====================

FiveUI::FiveUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> FiveUI::setup_players() {
    auto make_p = [this](const string& label, char sym) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM) {
            return make_shared<bgf::RandomPlayer<char>>(name, sym);
        }
        if (type == bgf::PlayerType::AI) {
            return make_shared<FiveAI>(name, sym);
        }
        return make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
        };

    return { make_p("Player X", 'X'), make_p("Player O", 'O') };
}

optional<bgf::Move<char>> FiveUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and col (0 to 4): ";
    while (!(cin >> r >> c) || r < 0 || r > 4 || c < 0 || c > 4) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter two numbers from 0 to 4: ";
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}