//
// Created by vanog on 27.11.2026.
//

#include "FleetPlacement.h"

#include <iostream>
#include <stdexcept>

#include "Board.h"
#include "Direction.h"


FleetPlacement::FleetPlacement() : generator(std::random_device{}()) {}

bool FleetPlacement::placeRandomShip(Board &board, ShipType type) {
    std::uniform_int_distribution<std::size_t> coordinateDistribution(0, board.getSize() - 1);
    std::uniform_int_distribution<std::size_t> directionDistribution(0, 1);

    for (std::size_t i = 0; i < 1000; ++i) {
        std::size_t randomRow = coordinateDistribution(generator);
        std::size_t randomColumn = coordinateDistribution(generator);
        Direction direction = directionDistribution(generator) == 0 ? Direction::Horizontal : Direction::Vertical;

        if (board.placeShip(randomRow, randomColumn, type, direction)) {
            return true;
        }
    }
    return false;
}

void FleetPlacement::placeAutomatically(Board& board) {
    for (std::size_t i = 0; i < 100; ++i) {
        Board temporaryBoard;
        bool success = true;
        for (ShipType shipType : fleet) {
            if (!placeRandomShip(temporaryBoard, shipType)) {
                success = false;
                break;
            }
        }
        if (success) {
            board = temporaryBoard;
            return;
        }
    }
    throw std::runtime_error("Unable to place the fleet");
}

bool FleetPlacement::placeManualShip(Board& board, ShipType type, const ConsoleUI& ui) {
    Ship ship(type);
    ui.clearScreen();
    ui.drawBoard(board, true);
    while (true) {
        std::cout << "Place a ship of length " << ship.getLength() << '\n';
        Coordinate coordinates{};
        if (!ui.readPlacementCoordinates(coordinates)) {
            return false;
        }
        Direction direction = ship.getLength() == 1
            ? Direction::Horizontal : ui.readDirection();
        if (board.placeShip(coordinates.row, coordinates.col, type, direction)) {
            return true;
        }
        std::cout << "Invalid placement. Ships must not touch or extend beyond the board.\n";
    }
}

void FleetPlacement::placeManually(Board& board, const ConsoleUI& ui) {
    while (true) {
        Board temporaryBoard;
        bool success = true;
        for (ShipType shipType : fleet) {
            if (!placeManualShip(temporaryBoard, shipType, ui)) {
                success = false;
                break;
            }
        }
        if (success) {
            board = temporaryBoard;
            ui.clearScreen();
            ui.drawBoard(board, true);
            std::cout << "All ships have been placed!\n";
            ui.waitForEnter();
            return;
        }
    }
}
