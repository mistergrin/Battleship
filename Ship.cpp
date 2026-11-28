//
// Created by vanog on 19.11.2026.
//

#include "Ship.h"

Ship::Ship(ShipType type)
    : shipType(type)
{}

size_t Ship::getLength() const {
    switch (shipType) {
        case ShipType::OneDeck:
            return 1;

        case ShipType::TwoDeck:
            return 2;

        case ShipType::ThreeDeck:
            return 3;

        case ShipType::FourDeck:
            return 4;
    }
    return 0;
}

bool Ship::isSunk() const {
    size_t shipLength = getLength();

    if (shipLength == hits) {
        return true;
    }
    return false;
}

void Ship::hit() {
    size_t shipLength = getLength();
    if (shipLength > hits) {
        hits++;
    }
}
