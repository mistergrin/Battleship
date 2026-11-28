    //
// Created by vanog on 19.11.2026.
//

#ifndef SEM_SHIP_H
#define SEM_SHIP_H
#include <cstddef>

#include "ShipType.h"


class Ship {

private:
    ShipType shipType;
    size_t hits = 0;

public:
    explicit Ship(ShipType type);

    std::size_t getLength() const;

    void hit();

    bool isSunk() const;
};


#endif //SEM_SHIP_H
