#include "Misere_Game.h"
#include <algorithm>
#include <iostream>

//  MisereBoard 

MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, ' ') {
}

bool MisereBoard::has_three_in_a_row(char s) const {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
    }
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;

    return false;
}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = sym;
    n_moves++;
    return true;
}

bool MisereBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == ' ') {
        return false;
    }

    board[x][y] = ' ';
    n_moves--;
    return true;
}

bool MisereBoard::is_win(const bgf::Player<char>& player) const {
    return false;
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return has_three_in_a_row(player.get_symbol());
}

bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9) && !has_three_in_a_row('X') && !has_three_in_a_row('O');
}

std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    return std::make_unique<MisereBoard>(*this);
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

//  MisereAIPlayer 

MisereAIPlayer::MisereAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

int MisereAIPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_my_turn) const {
    char my_sym = this->symbol;
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';

    bgf::Player<char> me("AI", my_sym, bgf::PlayerType::AI);
    bgf::Player<char> opp("Human", opp_sym, bgf::PlayerType::HUMAN);

    if (sim_board.is_lose(me)) return -10 + depth;
    if (sim_board.is_lose(opp)) return 10 - depth;
    if (sim_board.is_draw(me)) return 0;

    if (is_my_turn) {
        int best = -1000;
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
        int best = 1000;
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

std::optional<bgf::Move<char>> MisereAIPlayer::choose_move() {
    const bgf::Board<char>* current_board = this->get_board_ptr();
    if (!current_board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = current_board->clone();
    std::vector<bgf::Move<char>> moves = sim_board->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = -1000;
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

//  MisereConsoleUI 

MisereConsoleUI::MisereConsoleUI() : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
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
            players[i] = std::make_shared<MisereAIPlayer>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0-2): ";
    std::cin >> x >> y;

    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}