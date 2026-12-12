#include "Diamond_Game.h"
#include <cmath>
#include <iostream>

// DiamondBoard 

DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, '#') {
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (is_inside_diamond(r, c)) {
                board[r][c] = ' ';
            }
        }
    }
}

bool DiamondBoard::is_inside_diamond(int r, int c) const {
    return (std::abs(r - 2) + std::abs(c - 2)) <= 2;
}

bool DiamondBoard::has_line_of_length(char s, int target_len, int direction) const {
    int dr[4] = { 0, 1, 1,  1 };
    int dc[4] = { 1, 0, 1, -1 };

    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (board[r][c] != s) continue;

            int count = 0;
            for (int step = 0; step < target_len; step++) {
                int nr = r + step * dr[direction];
                int nc = c + step * dc[direction];
                if (in_bounds(nr, nc) && board[nr][nc] == s) {
                    count++;
                }
                else {
                    break;
                }
            }
            if (count == target_len) return true;
        }
    }
    return false;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || !is_inside_diamond(x, y) || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = sym;
    n_moves++;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || !is_inside_diamond(x, y) || board[x][y] == ' ') {
        return false;
    }

    board[x][y] = ' ';
    n_moves--;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int dir3 = 0; dir3 < 4; dir3++) {
        if (!has_line_of_length(s, 3, dir3)) continue;

        for (int dir4 = 0; dir4 < 4; dir4++) {
            if (dir3 == dir4) continue;
            if (has_line_of_length(s, 4, dir4)) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 13) && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (is_inside_diamond(r, c) && board[r][c] == ' ') {
                moves.push_back(bgf::Move<char>(r, c, symbol));
            }
        }
    }
    return moves;
}

//  DiamondAIPlayer 

DiamondAIPlayer::DiamondAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

int DiamondAIPlayer::evaluate_board(const bgf::Board<char>& sim_board) const {
    char my_sym = this->symbol;
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';
    int score = 0;

    if (sim_board.get_cell(2, 2) == my_sym) score += 20;
    else if (sim_board.get_cell(2, 2) == opp_sym) score -= 20;

    for (int r = 1; r <= 3; r++) {
        for (int c = 1; c <= 3; c++) {
            if (sim_board.get_cell(r, c) == my_sym) score += 5;
            else if (sim_board.get_cell(r, c) == opp_sym) score -= 5;
        }
    }

    return score;
}

int DiamondAIPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_my_turn) const {
    char my_sym = this->symbol;
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';

    bgf::Player<char> me("AI", my_sym, bgf::PlayerType::AI);
    bgf::Player<char> opp("Human", opp_sym, bgf::PlayerType::HUMAN);

    if (sim_board.is_win(me)) return 1000 - depth;
    if (sim_board.is_win(opp)) return -1000 + depth;
    if (sim_board.is_draw(me)) return 0;

    if (depth == 3) {
        return evaluate_board(sim_board);
    }

    if (is_my_turn) {
        int best = -10000;
        std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(my_sym);
        for (const auto& m : moves) {
            sim_board.update_board(m);
            int score = minimax(sim_board, depth + 1, false);
            sim_board.undo_move(m);
            if (score > best) best = score;
        }
        return best;
    }
    else {
        int best = 10000;
        std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(opp_sym);
        for (const auto& m : moves) {
            sim_board.update_board(m);
            int score = minimax(sim_board, depth + 1, true);
            sim_board.undo_move(m);
            if (score < best) best = score;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> DiamondAIPlayer::choose_move() {
    const bgf::Board<char>* current_board = this->get_board_ptr();
    if (!current_board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = current_board->clone();
    std::vector<bgf::Move<char>> moves = sim_board->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = -10000;
    bgf::Move<char> best_move = moves[0];

    for (const auto& m : moves) {
        sim_board->update_board(m);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(m);

        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }

    return best_move;
}

//  DiamondConsoleUI

DiamondConsoleUI::DiamondConsoleUI() : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };
    std::string labels[2] = { "Player 1 (X)", "Player 2 (O)" };

    for (int i = 0; i < 2; i++) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
        else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<DiamondAIPlayer>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol()
        << "), enter row and col (0-4, '#' cells are blocked): ";
    std::cin >> x >> y;

    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}