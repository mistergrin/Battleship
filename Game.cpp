//
// Created by vanog on 23.11.2026.
//

#include "Game.h"

Game::Game(bool plainMode)
    : player("Player"),
      computer("Computer"), ui(plainMode) {
}

void Game::setupGame() {
    fleetPlacement.placeManually(player.getBoard(), ui);
    fleetPlacement.placeAutomatically(computer.getBoard());
}

void Game::playerTurn() {
    ui.displayBoards(player.getBoard(), computer.getBoard());
    while (true) {
        Coordinate coordinates = ui.readCoordinates();
        ShotResult result = computer.getBoard().shoot(coordinates.row, coordinates.col);

        ui.rememberShot(player.getName(), coordinates, result);
        ui.displayBoards(player.getBoard(), computer.getBoard());

        if (computer.getBoard().allShipsSunk()) {
            return;
        }
        ui.waitForEnter();
        if (result == ShotResult::Miss) {
            return;
        }
        ui.displayBoards(player.getBoard(), computer.getBoard());
    }
}

void Game::computerTurn() {
    while (true) {
        Coordinate coordinates = ai.chooseShot(player.getBoard());
        ShotResult result = player.getBoard().shoot(coordinates.row, coordinates.col);

        ui.rememberShot(computer.getName(), coordinates, result);
        ui.displayBoards(player.getBoard(), computer.getBoard());

        if (player.getBoard().allShipsSunk()) {
            return;
        }
        ui.waitForEnter();
        if (result == ShotResult::Miss) {
            return;
        }
    }
}

bool Game::isGameOver() const {
    return player.getBoard().allShipsSunk() || computer.getBoard().allShipsSunk();
}

void Game::displayWinner() const {
    if (player.getBoard().allShipsSunk()) {
        ui.displayWinner(computer.getName());
    }
    else if (computer.getBoard().allShipsSunk())    {
        ui.displayWinner(player.getName());
    }
}

void Game::run() {
    ui.showWelcome();
    setupGame();
    while (!isGameOver()) {
        playerTurn();
        if (isGameOver()) {
            break;
        }
        computerTurn();
    }
    displayWinner();
}

