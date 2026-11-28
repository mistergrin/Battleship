//
// Created by vanog on 23.11.2026.
//

#ifndef SEM_GAME_H
#define SEM_GAME_H
#include "ComputerAI.h"
#include "FleetPlacement.h"
#include "Player.h"


class Game {
private:
    Player player;
    Player computer;
    FleetPlacement fleetPlacement;

    ComputerAI ai;
    ConsoleUI ui;

    void setupGame();

    void playerTurn();
    void computerTurn();

    bool isGameOver() const;

    void displayWinner() const;

public:
    explicit Game(bool plainMode = false);

    void run();
};

#endif //SEM_GAME_H
