//
// Created by vanog on 23.11.2026.
//

#ifndef SEM_CONSOLEUI_H
#define SEM_CONSOLEUI_H
#include <string>

#include "Board.h"
#include "Coordinate.h"


class ConsoleUI {
private:
    bool plain;
    std::string lastShot;
    void drawRow(const Board& board, std::size_t row, bool showShips) const;
    void printSymbol(char symbol) const;
    bool readCoordinatesImpl(Coordinate& coordinate, bool allowRestart) const;

public:
    explicit ConsoleUI(bool plainMode = false) : plain(plainMode) {}

    static void showHelp();
    void showWelcome();
    void drawBoard(const Board& board, bool showShips) const;
    Coordinate readCoordinates() const;
    bool readPlacementCoordinates(Coordinate& coordinate) const;

    Direction readDirection() const;
    void clearScreen() const;
    void displayBoards(const Board& playerBoard, const Board& enemyBoard) const;
    void rememberShot(const std::string& name, const Coordinate& coordinate, ShotResult result);
    void waitForEnter() const;
    void displayWinner(const std::string& winnerName) const;
};


#endif //SEM_CONSOLEUI_H
