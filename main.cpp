#include "Game.h"
#include "Input.h"
#include <iostream>
#include <fstream>

int main() {
    Input::init();
    Game game;
    std::ifstream saveFile("save.txt");
    if (saveFile.good()) {
        std::cout << "Load save? (y/n): ";
        char choice;
        std::cin >> choice;
        if (choice == 'y' || choice == 'Y') {
            if (game.loadGame()) {
                std::cout << "Game loaded!\n";
            } else {
                std::cout << "Load failed, starting new game.\n";
                game.init();
            }
        } else {
            game.init();
        }
    } else {
        game.init();
    }
    game.run();
    return 0;
}