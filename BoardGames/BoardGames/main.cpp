#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include "FiveByFive_Game.h"
#include "Word_Game.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "fourbyfour_xo.h"
#include "pyrmaid_xo.h"
#include "Numerical_Game(9).h"
#include "Infinity_Game.h"
#include "Memory_Game.h"
#include <iostream>
#include <limits>
using namespace std;

void play_xo() {
    auto ui = make_shared<XOConsoleUI>();
    auto board = make_shared<XOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_sus() {
    auto ui = make_shared<SUS_UI>();
    auto board = make_shared<SUS_Board>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_four_in_a_row() {
    auto ui = make_shared<FourInARow_UI>();
    auto board = make_shared<FourInARow_Board>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_five() {
    auto ui = make_shared<FiveUI>();
    auto board = make_shared<FiveBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_word() {
    auto ui = make_shared<WordUI>();
    auto board = make_shared<WordBoard>("dic.txt");
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_misere() {
    auto ui = make_shared<MisereConsoleUI>();
    auto board = make_shared<MisereBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_diamond() {
    auto ui = make_shared<DiamondConsoleUI>();
    auto board = make_shared<DiamondBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_four_by_four() {
    auto ui = make_shared<fourbyfourUI>();
    auto board = make_shared<fourbyfourBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_pyramid() {
    auto ui = make_shared<PyramidUI>();
    auto board = make_shared<pyramidBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_numerical() {
    auto ui = make_shared<game::NumericalConsoleUI>();
    auto board = make_shared<game::NumericalBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> engine(board, players, ui);
    engine.run();
}

void play_infinity() {
    auto ui = make_shared<games::InfinityConsoleUI>();
    auto board = make_shared<games::InfinityBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_memory() {
    auto ui = make_shared<MemoryConsoleUI>();
    auto board = make_shared<MemoryBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

int main() {
    int choice;
    while (true) {
        cout << "\nGames Menu:\n";
        cout << "1. SUS\n";
        cout << "2. Four-in-a-row\n";
        cout << "3. 5x5 Tic Tac Toe\n";
        cout << "4. Word Tic-tac-toe\n";
        cout << "5. Misere Tic Tac Toe\n";
        cout << "6. Diamond Tic-Tac-Toe\n";
        cout << "7. 4x4 Tic-Tac-Toe\n";
        cout << "8. Pyramid Tic-Tac-Toe\n";
        cout << "9. Numerical Tic-Tac-Toe\n";
        cout << "10. Infinity Tic-Tac-Toe\n";
        cout << "11. Memory Tic-Tac-Toe\n";
        cout << "12. Classic X-O\n";
        cout << "0. Exit\n";
        cout << "Choose a game: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        if (choice == 1) play_sus();
        else if (choice == 2) play_four_in_a_row();
        else if (choice == 3) play_five();
        else if (choice == 4) play_word();
        else if (choice == 5) play_misere();
        else if (choice == 6) play_diamond();
        else if (choice == 7) play_four_by_four();
        else if (choice == 8) play_pyramid();
        else if (choice == 9) play_numerical();
        else if (choice == 10) play_infinity();
        else if (choice == 11) play_memory();
        else if (choice == 12) play_xo();
        else cout << "Invalid choise, try again.\n";
    }
    return 0;
}