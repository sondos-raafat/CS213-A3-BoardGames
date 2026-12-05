#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical_Game(9).h"
#include "Infinity_Game.h"
#include <iostream>
#include <limits>
#include <memory>

using namespace std;

void runXO() {
    auto ui = make_shared<XOConsoleUI>();
    auto board = make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void runNumerical() {
    auto ui = make_shared<game::NumericalConsoleUI>();
    auto board = make_shared<game::NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> engine(board, players, ui);
    engine.run();
}

void runInfinity() {
    auto ui = make_shared<games::InfinityConsoleUI>();
    auto board = make_shared<games::InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

int main() {
    int choice;

    while (true) {
        cout << endl << "==============================" << endl;
        cout << "   FCAI Board Games Menu" << endl;
        cout << "==============================" << endl;
        cout << "1. Classic X-O (3x3)" << endl;
        cout << "2. Numerical Tic-Tac-Toe (9)" << endl;
        cout << "3. Infinity Tic-Tac-Toe (11)" << endl;
        cout << "0. Exit" << endl;
        cout << "Choose a game: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        if (choice == 0) {
            cout << "Exiting..." << endl;
            break;
        }

        switch (choice) {
        case 1:
            runXO();
            break;
        case 2:
            runNumerical();
            break;
        case 3:
            runInfinity();
            break;
        default:
            cout << "Invalid choice. Try again." << endl;
            break;
        }
    }

    return 0;
}