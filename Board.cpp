//
// Created by vanog on 18.11.2026.
//

#include <algorithm>
#include "Board.h"

#include <stdexcept>


Board::Board() = default;

bool Board::isWithinBounds(std::size_t row, std::size_t col, std::size_t length, Direction direction) const {
    if (length == 0 || row >= SIZE || col >= SIZE) {
        return false;
    }

    switch (direction) {
        case Direction::Horizontal:
            return length <= SIZE - col;

        case Direction::Vertical:
            return length <= SIZE - row;

        default:
            return false;
    }
}

bool Board::isAreaFree(std::size_t row, std::size_t col, std::size_t length, Direction direction) const {
    std::size_t endRow = row;
    std::size_t endCol = col;

    if (direction == Direction::Horizontal) {
        endCol += length - 1;
    } else {
        endRow += length - 1;
    }

    std::size_t minRow = row > 0 ? row - 1 : 0;
    std::size_t minCol = col > 0 ? col - 1 : 0;

    std::size_t maxRow = std::min(SIZE - 1, endRow + 1);
    std::size_t maxCol = std::min(SIZE - 1, endCol + 1);

    for (std::size_t r = minRow; r <= maxRow; ++r) {
        for (std::size_t c = minCol; c <= maxCol; ++c) {
            if (cells[r][c].shipIndex != -1) {
                return false;
            }
        }
    }

    return true;
}

bool Board::canPlaceShip(std::size_t row, std::size_t col, std::size_t length, Direction direction) const {
    return isWithinBounds(row, col, length, direction) &&
           isAreaFree(row, col, length, direction);
}

bool Board::placeShip(std::size_t row, std::size_t col, ShipType type, Direction direction) {
    Ship ship(type);
    std::size_t length = ship.getLength();

    if (!canPlaceShip(row, col, length, direction)) {
        return false;
    }

    ships.emplace_back(type);
    int shipIndex = static_cast<int>(ships.size() - 1);

    for (std::size_t i = 0; i < length; ++i) {
        std::size_t currentRow = row;
        std::size_t currentCol = col;
        if (direction == Direction::Horizontal) {
            currentCol += i;
        } else {
            currentRow += i;
        }
        cells[currentRow][currentCol].shipIndex = shipIndex;
    }
    return true;
}

ShotResult Board::shoot(std::size_t row, std::size_t col) {
    if (row >= SIZE || col >= SIZE) {
        return ShotResult::OutOfBounds;
    }

    Cell& cell = cells[row][col];
    if (cell.isShot) {
        return ShotResult::AlreadyShot;
    }

    cell.isShot = true;
    if (cell.shipIndex == -1) {
        return ShotResult::Miss;
    }
    Ship& ship = ships[cell.shipIndex];
    ship.hit();

    if (ship.isSunk()) {
        return ShotResult::Sunk;
    }

    return ShotResult::Hit;
}

bool Board::allShipsSunk() const {
    if (ships.empty()) {
        return false;
    }

    for (const Ship& ship : ships) {
        if (!ship.isSunk()) {
            return false;
        }
    }

    return true;
}

std::vector<Coordinate> Board::getUnshotCoordinates() const {
    std::vector<Coordinate> result;
    for (std::size_t row = 0; row < SIZE; ++row) {
        for (std::size_t col = 0; col < SIZE; ++col) {
            if (!cells[row][col].isShot) {
                result.push_back(Coordinate{row,col});
            }
        }
    }
    return result;

}

const Cell& Board::getCell(std::size_t row, std::size_t col) const {
    if (row >= SIZE || col >= SIZE) {
        throw std::out_of_range("Invalid cell coordinates");
    }

    return cells[row][col];
}

std::size_t Board::getSize() const {
    return SIZE;
}
