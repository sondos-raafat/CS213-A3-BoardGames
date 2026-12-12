#include "SUS_Game.h" 
#include <algorithm>
#include <iostream>
#include <limits>
#include <string>

SUS_Board::SUS_Board(char first_symbol, char blank)
: bgf::Board<char>(SIZE, SIZE, blank) {
    set_first_symbol(first_symbol);
}
void SUS_Board::set_first_symbol(char first_symbol) {
    char chosen = (first_symbol == 'U' || first_symbol =='u') ? 'U' : 'S';
    p1_symbol = chosen;
    p2_symbol = (p1_symbol == 'S') ? 'U' : 'S';
}

int SUS_Board::count_sus_sequences() const {
    int count = 0;

    for (int r = 0; r < SIZE; ++r) {
        if (board[r][0] == 'S' && board[r][1] == 'U' && board[r][2] == 'S') {
            ++count;
        }
    }
    for (int c = 0; c < SIZE; ++c) {
        if (board[0][c] == 'S' && board[1][c] == 'U' && board[2][c] == 'S') {
            ++count;
        }
    }
    if (board[0] [0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') {
        ++count;
    }
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] =='S') {
        ++count;
    }
    return count;
}

int SUS_Board::score_for_symbol(char sym) const {
    if (sym == p1_symbol) return p1_score;
    if (sym == p2_symbol) return p2_score;
    return 0;
}
int SUS_Board::opponent_score_for_symbol(char sym) const {
    if (sym == p1_symbol) return p2_score;
    if (sym == p2_symbol) return p1_score;
    return 0;
}

bool SUS_Board::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();
    
    if (!in_bounds(r, c)) return false;
    if (board[r][c] != EMPTY) return false;
    if (sym != 'S' && sym != 'U') return false;

    char expected = (n_moves % 2 == 0) ? p1_symbol : p2_symbol;
    if (sym != expected) return false;

    int before_count = count_sus_sequences();
    board[r][c] = sym;
    ++n_moves;
    int after_count = count_sus_sequences();

    int gained = std::max(0, after_count - before_count);
    if (gained > 0) {
        if (sym == p1_symbol) p1_score += gained;
        else if (sym == p2_symbol) p2_score += gained;
    }
    return true;
}

bool SUS_Board::is_win(const bgf::Player<char>& player) const {
    if (n_moves < SIZE * SIZE) return false;
    return score_for_symbol(player.get_symbol()) > opponent_score_for_symbol(player.get_symbol());
}

bool SUS_Board::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < SIZE * SIZE) return false;
    return score_for_symbol(player.get_symbol()) < opponent_score_for_symbol(player.get_symbol());
}
bool SUS_Board::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < SIZE * SIZE) return false;
    return score_for_symbol(player.get_symbol()) == opponent_score_for_symbol(player.get_symbol());
}

std::vector<bgf::Move<char>> SUS_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    char expected = (n_moves % 2 == 0) ? p1_symbol : p2_symbol;
    char use_sym = (symbol == 'S' || symbol == 'U') ? symbol : expected;

    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (board[r][c] == EMPTY) {
                moves.emplace_back(r, c, use_sym);
            }
        }
    }
    return moves;
}
std::unique_ptr<bgf::Board<char>> SUS_Board::clone() const {
    return std::make_unique<SUS_Board>(*this);
}
int SUS_Board::get_p1_score() const {
    return p1_score;
}
int SUS_Board::get_p2_score() const {
    return p2_score;
}
char SUS_Board::get_p1_symbol() const {
    return p1_symbol;
}
char SUS_Board::get_p2_symbol() const {
    return p2_symbol;
}
SUS_UI::SUS_UI() : bgf::ConsoleUI<char>(1) {}
char SUS_UI::prompt_first_letter() {
    char ch;
    std::cout << "Choose letter for Player 1 (S or U): ";
    while (!(std::cin >> ch) || (ch != 'S' && ch != 's' && ch != 'U' && ch != 'u')) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter S or U: ";
    }
    return (ch == 'u' || ch == 'U') ? 'U' : 'S';
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUS_UI::setup_players() {
    char p1_sym = prompt_first_letter();
    char p2_sym = (p1_sym == 'S') ? 'U' : 'S';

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
    return { make_p(n1, p1_sym, t1), make_p(n2, p2_sym, t2) };
}
std::optional<bgf::Move<char>> SUS_UI::get_human_move(const bgf::Player<char>& player) {
    int r = -1, c = -1;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") enter row and col (0-2): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}