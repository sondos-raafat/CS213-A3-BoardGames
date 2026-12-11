#include "FourInARow_Game.h"
#include <iostream>
#include <limits>
#include <string>

FourInARow_Board::FourInARow_Board(char blank)
    : bgf::Board<char>(ROWS, COLS, blank) {}

int FourInARow_Board::find_available_row(int col) const {
    if (col < 0 || col >= COLS) return -1;
    for (int r = ROWS - 1; r >= 0; --r) {
        if (board[r][col] == EMPTY) {
            return r;
        }
    }
    return -1;
}

bool FourInARow_Board::check_direction(int r, int c, int dr, int dc, char sym) const {
    int end_r = r + dr * (WIN_LEN - 1);
    int end_c = c + dc * (WIN_LEN - 1);
    if (!in_bounds(end_r, end_c)) return false;

    for (int i = 0; i < WIN_LEN; ++i) {
        if (board[r + dr * i][c + dc * i] != sym) {
            return false;
        }
    }
    return true;
}

bool FourInARow_Board::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = move.get_symbol();

    if (col < 0 || col >= COLS) return false;
    if (sym == EMPTY || (sym != 'X' && sym != 'O')) return false;

    int row = find_available_row(col);
    if (row == -1) return false;

    board[row][col] = sym;
    ++n_moves;
    return true;
}

bool FourInARow_Board::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            if (board[r][c] != sym) continue;
            if (check_direction(r, c, 0, 1, sym) ||
                check_direction(r, c, 1, 0, sym) ||
                check_direction(r, c, 1, 1, sym) ||
                check_direction(r, c, 1, -1, sym)) {
                return true;
            }
        }
    }
    return false;
}

bool FourInARow_Board::is_lose(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            char other = board[r][c];
            if (other == EMPTY || other == sym) continue;
            if (check_direction(r, c, 0, 1, other) ||
                check_direction(r, c, 1, 0, other) ||
                check_direction(r, c, 1, 1, other) ||
                check_direction(r, c, 1, -1, other)) {
                return true;
            }
        }
    }
    return false;
}

bool FourInARow_Board::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < ROWS * COLS) return false;
    return !is_win(player) && !is_lose(player);
}

std::vector<bgf::Move<char>> FourInARow_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    char turn_sym = (n_moves % 2 == 0) ? 'X' : 'O';
    char use_sym = (symbol == 'X' || symbol == 'O') ? symbol : turn_sym;

    for (int c = 0; c < COLS; ++c) {
        int r = find_available_row(c);
        if (r != -1) {
            moves.emplace_back(r, c, use_sym);
        }
    }
    return moves;
}

std::unique_ptr<bgf::Board<char>> FourInARow_Board::clone() const {
    return std::make_unique<FourInARow_Board>(*this);
}

FourInARow_UI::FourInARow_UI() : bgf::ConsoleUI<char>(1) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARow_UI::setup_players() {
    std::string n1 = prompt_player_name("Player 1");
    bgf::PlayerType t1 = prompt_player_type("Player 1");

    std::string n2 = prompt_player_name("Player 2");
    bgf::PlayerType t2 = prompt_player_type("Player 2");

    auto make_p = [](const std::string& name, char sym, bgf::PlayerType type)
        -> std::shared_ptr<bgf::Player<char>> {
        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
        }
        return std::make_shared<bgf::Player<char>>(name, sym, type);
    };

    return { make_p(n1, 'X', t1), make_p(n2, 'O', t2) };
}

std::optional<bgf::Move<char>> FourInARow_UI::get_human_move(const bgf::Player<char>& player) {
    int col = -1;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") enter column (0-6): ";
    if (!(std::cin >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(0, col, player.get_symbol());
}