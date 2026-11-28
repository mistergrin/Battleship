//
// Created by vanog on 23.11.2026.
//

#include "ConsoleUI.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

const char columnLabels[] = "    A B C D E F G H I J ";
const char hitColor[] = "\033[1;31m";
const char missColor[] = "\033[36m";
const char shipColor[] = "\033[32m";
const char resetColor[] = "\033[0m";

void ConsoleUI::printSymbol(char symbol) const {
    const char* color = nullptr;
    switch (symbol) {
        case '#': color = shipColor; break;
        case 'X': color = hitColor; break;
        case 'o': color = missColor; break;
    }
    if (plain || !color) {
        std::cout << symbol;
    } else {
        std::cout << color << symbol << resetColor;
    }
}

void ConsoleUI::drawRow(const Board& board, std::size_t row, bool showShips) const {
    std::cout << std::setw(2) << row + 1 << "  ";
    for (std::size_t col = 0; col < board.getSize(); ++col) {
        const Cell& cell = board.getCell(row, col);
        char symbol = '.';
        if (cell.isShot) {
            symbol = cell.shipIndex == -1 ? 'o' : 'X';
        } else if (showShips && cell.shipIndex != -1) {
            symbol = '#';
        }
        printSymbol(symbol);
        std::cout << ' ';
    }
}

void ConsoleUI::showHelp() {
    std::cout << "BATTLESHIP\n"
              << "Usage: sem [--plain | --help]\n"
              << "Place your fleet on a 10x10 board; enter coordinates A1-J10.\n"
              << "In the start menu, --plain turns colors off and --color turns them on.\n"
              << "Choose H (horizontal) or V (vertical) for multi-cell ships.\n"
              << "Ships must not touch, even diagonally.\n"
              << "Enter R at a placement coordinate prompt to restart placement.\n"
              << "Enter a target coordinate on your turn.\n"
              << "A hit or sunk ship grants another shot; a miss ends your turn.\n"
              << "Destroy all enemy ships to win.\n"
              << "Symbols: # ship, X hit, o miss, . unknown/water.\n";
}

void ConsoleUI::showWelcome() {
    std::cout << "BATTLESHIP\n"
              << "Sink the computer's fleet before it sinks yours.\n\n"
              << "Place your fleet\n"
              << "  Enter a cell (e.g. B7), then H for right or V for down.\n"
              << "  Single-cell ships only need a coordinate.\n"
              << "  Leave a gap between ships, even diagonally.\n"
              << "  Enter R instead of a coordinate to restart placement.\n\n"
              << "Take a shot\n"
              << "  Choose a target from A1 to J10. A hit gives you another shot.\n"
              << "  After a miss, the computer plays.\n\n";
    std::string input;
    do {
        std::cout << "Enter to start | --help for rules | --plain or --color: ";
        if (!std::getline(std::cin, input)) {
            throw std::runtime_error("Input closed");
        }
        if (input == "--help") {
            showHelp();
        } else if (input == "--plain") {
            plain = true;
            std::cout << "Plain mode enabled.\n";
        } else if (input == "--color") {
            plain = false;
            std::cout << "Color mode enabled.\n";
        } else if (!input.empty()) {
            std::cout << "Unknown command.\n";
        }
    } while (!input.empty());
}

void ConsoleUI::drawBoard(const Board& board, bool showShips) const {
    std::cout << columnLabels;
    std::cout << '\n';
    for (std::size_t row = 0; row < board.getSize(); ++row) {
        drawRow(board, row, showShips);
        std::cout << '\n';
    }
}

Coordinate ConsoleUI::readCoordinates() const {
    Coordinate coordinate{};
    readCoordinatesImpl(coordinate, false);
    return coordinate;
}

bool ConsoleUI::readPlacementCoordinates(Coordinate& coordinate) const {
    return readCoordinatesImpl(coordinate, true);
}

bool ConsoleUI::readCoordinatesImpl(Coordinate& coordinate, bool allowRestart) const {
    while (true) {
        std::string result;
        std::cout << (allowRestart ? "Enter coordinates (A1-J10, R to restart): "
                                   : "Your turn - fire at (A1-J10): ");
        if (!std::getline(std::cin, result)) {
            throw std::runtime_error("Input closed");
        }
        if (allowRestart && (result == "R" || result == "r")) {
            return false;
        }
        if (result.size() != 2 && result.size() != 3) {
            std::cout << "Invalid coordinate format. Try again.\n";
            continue;
        }
        char symbol = result[0];
        if (symbol >= 'a' && symbol <= 'j') {
            symbol = static_cast<char>(symbol - 'a' + 'A');
        }
        if (symbol < 'A' || symbol > 'J') {
            std::cout << "Invalid column. Try again.\n";
            continue;
        }
        std::size_t col = static_cast<std::size_t>(symbol - 'A');
        std::string rowString = result.substr(1);
        bool valid = true;
        for (char digit : rowString) {
            if (digit < '0' || digit > '9') {
                valid = false;
                break;
            }
        }
        if (!valid || rowString[0] == '0') {
            std::cout << "Invalid row. Try again.\n";
            continue;
        }
        int row = std::stoi(rowString);
        if (row < 1 || row > 10) {
            std::cout << "Invalid row. Try again.\n";
            continue;
        }
        coordinate = Coordinate{static_cast<std::size_t>(row - 1), col};
        return true;
    }
}

Direction ConsoleUI::readDirection() const {
    while (true) {
        std::string result;
        std::cout << "Enter direction (H/V): ";

        if (!std::getline(std::cin, result)) {
            throw std::runtime_error("Input closed");
        }

        if (result == "H" || result == "h") {
            return Direction::Horizontal;
        }

        if (result == "V" || result == "v") {
            return Direction::Vertical;
        }

        std::cout << "Invalid direction. Try again.\n";
    }
}

void ConsoleUI::clearScreen() const {
    // Redraw from row 1 in both color modes.
    std::cout << "\033[H\033[J" << std::flush;
}

void ConsoleUI::displayBoards(const Board& playerBoard, const Board& enemyBoard) const {
    clearScreen();
    constexpr int gap = 4;
    const int titleWidth = 4 + static_cast<int>(2 * playerBoard.getSize()) + gap;
    std::cout << std::left << std::setw(titleWidth) << "Your fleet" << std::right
              << "Enemy waters\n";
    std::cout << columnLabels;
    std::cout << std::string(gap, ' ');
    std::cout << columnLabels;
    std::cout << '\n';
    for (std::size_t row = 0; row < playerBoard.getSize(); ++row) {
        drawRow(playerBoard, row, true);
        std::cout << std::string(gap, ' ');
        drawRow(enemyBoard, row, false);
        std::cout << '\n';
    }
    std::cout << '\n';
    printSymbol('#');
    std::cout << " ship    ";
    printSymbol('X');
    std::cout << " hit    ";
    printSymbol('o');
    std::cout << " miss    . unknown/water\n";
    if (!lastShot.empty()) {
        std::cout << "Last shot: " << lastShot << '\n';
    }
}

void ConsoleUI::rememberShot(const std::string& name, const Coordinate& coordinate, ShotResult result) {
    lastShot = name + " -> ";
    if (result == ShotResult::OutOfBounds) {
        lastShot += "Coordinates are out of bounds!";
        return;
    }
    lastShot += static_cast<char>('A' + coordinate.col);
    lastShot += std::to_string(coordinate.row + 1) + ": ";
    const char* color = nullptr;
    const char* message = "";
    switch (result) {
        case ShotResult::Hit: message = "Hit!"; color = hitColor; break;
        case ShotResult::Sunk: message = "Sunk!"; color = hitColor; break;
        case ShotResult::Miss: message = "Miss!"; color = missColor; break;
        case ShotResult::AlreadyShot: message = "Already tried. Choose another cell."; break;
        case ShotResult::OutOfBounds: break;
    }
    if (!plain && color) lastShot += color;
    lastShot += message;
    if (!plain && color) lastShot += resetColor;
}

void ConsoleUI::waitForEnter() const {
    std::cout << "\nPress Enter to continue...";
    std::string input;

    if (!std::getline(std::cin, input)) {
        throw std::runtime_error("Input closed");
    }
}

void ConsoleUI::displayWinner(const std::string& winnerName) const {
    std::cout << "\n========================\n";
    std::cout << "       GAME OVER        \n";
    std::cout << "========================\n";
    std::cout << "Winner: " << winnerName << '\n';
}
