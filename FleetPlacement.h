//
// Created by vanog on 27.11.2026.
//

#ifndef SEM_FLEETPLACEMENT_H
#define SEM_FLEETPLACEMENT_H
#include <random>
#include <array>
#include "Board.h"
#include "ConsoleUI.h"

class FleetPlacement {
private:
    std::mt19937 generator;
    static constexpr std::array<ShipType, 10> fleet = {
        ShipType::FourDeck,
        ShipType::ThreeDeck,
        ShipType::ThreeDeck,
        ShipType::TwoDeck,
        ShipType::TwoDeck,
        ShipType::TwoDeck,
        ShipType::OneDeck,
        ShipType::OneDeck,
        ShipType::OneDeck,
        ShipType::OneDeck
    };

    bool placeRandomShip(Board& board, ShipType type);
    bool placeManualShip(Board& board,ShipType type,const ConsoleUI& ui);
public:
    FleetPlacement();

    void placeAutomatically(Board& board);
    void placeManually(Board& board, const ConsoleUI& ui);
};

#endif //SEM_FLEETPLACEMENT_H
