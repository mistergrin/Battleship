#include "catch.hpp"
#include "Board.h"
#include "ComputerAI.h"
#include "FleetPlacement.h"

#include <algorithm>
#include <map>
#include <vector>

TEST_CASE("Ships need a gap even diagonally") {
    Board board;
    REQUIRE(board.placeShip(0, 0, ShipType::OneDeck, Direction::Horizontal));
    REQUIRE_FALSE(board.placeShip(0, 1, ShipType::OneDeck, Direction::Horizontal));
    REQUIRE_FALSE(board.placeShip(1, 1, ShipType::OneDeck, Direction::Horizontal));
    REQUIRE(board.placeShip(0, 2, ShipType::OneDeck, Direction::Horizontal));
}

TEST_CASE("A vertical ship can end exactly at J10") {
    Board board;
    REQUIRE(board.placeShip(7, 9, ShipType::ThreeDeck, Direction::Vertical));
    REQUIRE(board.shoot(7, 9) == ShotResult::Hit);
    REQUIRE(board.shoot(8, 9) == ShotResult::Hit);
    REQUIRE(board.shoot(9, 9) == ShotResult::Sunk);
}

TEST_CASE("Only sinking the final ship ends the battle") {
    Board board;
    REQUIRE(board.placeShip(0, 0, ShipType::OneDeck, Direction::Horizontal));
    REQUIRE(board.placeShip(2, 0, ShipType::TwoDeck, Direction::Horizontal));
    REQUIRE(board.shoot(0, 0) == ShotResult::Sunk);
    REQUIRE_FALSE(board.allShipsSunk());
    REQUIRE(board.shoot(2, 0) == ShotResult::Hit);
    REQUIRE_FALSE(board.allShipsSunk());
    REQUIRE(board.shoot(2, 1) == ShotResult::Sunk);
    REQUIRE(board.allShipsSunk());
}

TEST_CASE("A repeated shot does not remove a second target") {
    Board board;
    REQUIRE(board.getUnshotCoordinates().size() == 100);
    REQUIRE(board.shoot(0, 0) == ShotResult::Miss);
    REQUIRE(board.getUnshotCoordinates().size() == 99);
    REQUIRE(board.shoot(0, 0) == ShotResult::AlreadyShot);
    REQUIRE(board.getUnshotCoordinates().size() == 99);
}

TEST_CASE("Computer chooses the only unshot cell") {
    Board board;
    ComputerAI computer;
    // Leave C7 available.
    for (std::size_t row = 0; row < board.getSize(); ++row) {
        for (std::size_t col = 0; col < board.getSize(); ++col) {
            if (row != 6 || col != 2) {
                board.shoot(row, col);
            }
        }
    }
    Coordinate target = computer.chooseShot(board);
    REQUIRE(target.row == 6);
    REQUIRE(target.col == 2);
}

TEST_CASE("Automatic placement produces the required fleet") {
    Board board;
    FleetPlacement placement;
    placement.placeAutomatically(board);

    std::map<int, int> lengthsByShip;
    for (std::size_t row = 0; row < board.getSize(); ++row) {
        for (std::size_t col = 0; col < board.getSize(); ++col) {
            int index = board.getCell(row, col).shipIndex;
            if (index != -1) {
                ++lengthsByShip[index];
            }
        }
    }
    std::vector<int> lengths;
    for (const auto& ship : lengthsByShip) {
        lengths.push_back(ship.second);
    }
    std::sort(lengths.begin(), lengths.end());
    const std::vector<int> expected = {1, 1, 1, 1, 2, 2, 2, 3, 3, 4};
    REQUIRE(lengths == expected);
}
