#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical_Game(9).h"
#include "Infinity_Game.h"
#include <iostream>
#include <limits>
#include <memory>

using namespace std;

// Runs the classic X-O game
void runXO() {
    auto ui = make_shared<XOConsoleUI>();       // console interface
    auto board = make_shared<XOBoard>();        // game board
    auto players = ui->setup_players();         // ask for the two players

    // The engine runs the game loop until someone wins or it is a draw
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

// Runs the Numerical Tic-Tac-Toe game
void runNumerical() {
    auto ui = make_shared<game::NumericalConsoleUI>();
    auto board = make_shared<game::NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> engine(board, players, ui);
    engine.run();
}

// Runs the Infinity Tic-Tac-Toe game
void runInfinity() {
    auto ui = make_shared<games::InfinityConsoleUI>();
    auto board = make_shared<games::InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

int main() {
    int choice;

    // Show the menu again and again until the user chooses to exit
    while (true) {
        cout << endl << "==============================" << endl;
        cout << "   FCAI Board Games Menu" << endl;
        cout << "==============================" << endl;
        cout << "1. Classic X-O (3x3)" << endl;
        cout << "2. Numerical Tic-Tac-Toe (9)" << endl;
        cout << "3. Infinity Tic-Tac-Toe (11)" << endl;
        cout << "0. Exit" << endl;
        cout << "Choose a game: ";

        // If the user typed something that is not a number, clear the error and ask again
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        // 0 means exit the program
        if (choice == 0) {
            cout << "Exiting..." << endl;
            break;
        }

        // Start the game the user chose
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
