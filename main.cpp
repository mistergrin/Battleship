#include "ConsoleUI.h"
#include "Game.h"

#include <exception>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "--help") {
        ConsoleUI::showHelp();
        return 0;
    }
    const bool plainMode = argc == 2 && std::string(argv[1]) == "--plain";
    if (argc != 1 && !plainMode) {
        std::cerr << "Invalid arguments. Use --help.\n";
        return 1;
    }
    try {
        Game game(plainMode);
        game.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
