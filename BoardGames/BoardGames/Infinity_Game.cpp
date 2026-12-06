#include "Infinity_Game.h"
#include <iostream>

namespace games{
    InfinityBoard::InfinityBoard() : bgf::Board<char>(N, N, BLANK) {}
    
    bool InfinityBoard::line_win(char sym) const {
        for (int i = 0; i < N; ++i) {
            if ((board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) ||
            (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym))
            return true;
        }
        return (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) ||
        (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym);
    } 
    
    bool InfinityBoard::update_board(const bgf::Move<char>& move) {
        int x = move.get_x(), y = move.get_y();
        if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
        
        board[x][y] = move.get_symbol();
        ++n_moves;
        order.push_back({x, y});

     if (order.size() > MAX_MOVES && !line_win(move.get_symbol())) {
            auto [ox, oy] = order.front();
            order.pop_front();
            if (in_bounds(ox, oy)) board[ox][oy] = BLANK;
        }
        return true;
    }
    bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
        return line_win(player.get_symbol());
    }
    bool InfinityBoard::is_draw(const bgf::Player<char>&) const {
        return false;
    }
    std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> moves;
        for (int x = 0; x < N; ++x)
        for (int y = 0; y < N; ++y)
        if (board[x][y] == BLANK) moves.emplace_back(x, y, symbol);
        return moves;
    }
    
       std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> p;
        char syms[2] = {'X', 'O'};
        for (int i = 0; i < 2; ++i) {
            std::string label = "Player " + std::to_string(i + 1) + " (" + syms[i] + ")";
            std::string name = prompt_player_name(label);
            bgf::PlayerType t = prompt_player_type(label);
            if (t == bgf::PlayerType::RANDOM || t == bgf::PlayerType::AI)
                p[i] = std::make_shared<bgf::RandomPlayer<char>>(name, syms[i]);
            else
                p[i] = std::make_shared<bgf::Player<char>>(name, syms[i], t);
        }
        return p;
    }

    std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
        int x =0, y = 0;
        display_message(player.get_name() + " (" + player.get_symbol() + ") row & col (0-2):");                             
        if (!(std::cin >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            return std::nullopt;
        } 
        return bgf::Move<char>(x, y, player.get_symbol());
    }
}
