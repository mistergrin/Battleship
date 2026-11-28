//
// Created by vanog on 18.11.2026.
//

#ifndef SEM_BOARD_H
#define SEM_BOARD_H
#include <array>
#include <vector>
#include "Direction.h"
#include "ShotResult.h"
#include "Ship.h"
#include "ShipType.h"
#include "Coordinate.h"

struct Cell {
    int shipIndex = -1;
    bool isShot = false;
};


class Board {

private:
    static constexpr size_t SIZE = 10;
    std::array<std::array<Cell, SIZE>, SIZE> cells{};
    std::vector<Ship> ships;

    bool canPlaceShip(std::size_t row,std::size_t col,std::size_t length,Direction direction) const;

    bool isWithinBounds(std::size_t row,std::size_t col,std::size_t length,Direction direction) const;
    bool isAreaFree(std::size_t row,std::size_t col,std::size_t length,Direction direction) const;

public:
    Board();

    bool placeShip(size_t row, size_t col, ShipType type, Direction direction);
    
    ShotResult shoot(size_t row, size_t col);

    bool allShipsSunk() const;

    const Cell& getCell(std::size_t row, std::size_t col) const;

    std::vector<Coordinate> getUnshotCoordinates() const;

    std::size_t getSize() const;
};


#endif //SEM_BOARD_H
