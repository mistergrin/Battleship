//
// Created by vanog on 23.11.2026.
//

#include "catch.hpp"
#include "Board.h"

TEST_CASE("Ship can be placed on an empty board") {
    Board board;

    bool placed = board.placeShip(
        2, 3,
        ShipType::ThreeDeck,
        Direction::Horizontal
    );

    REQUIRE(placed);
}

TEST_CASE("Ship cannot be placed outside the board") {
    Board board;

    REQUIRE_FALSE(board.placeShip(
        0, 8,
        ShipType::ThreeDeck,
        Direction::Horizontal
    ));

    REQUIRE_FALSE(board.placeShip(
        8, 0,
        ShipType::FourDeck,
        Direction::Vertical
    ));

    REQUIRE_FALSE(board.placeShip(
        10, 0,
        ShipType::OneDeck,
        Direction::Horizontal
    ));
}

TEST_CASE("Shooting a ship") {
    Board board;

    REQUIRE(board.placeShip(
        4, 4,
        ShipType::TwoDeck,
        Direction::Horizontal
    ));

    REQUIRE(board.shoot(4, 4) == ShotResult::Hit);

    REQUIRE(board.shoot(4, 5) == ShotResult::Sunk);
}

TEST_CASE("Cannot shoot the same cell twice") {
    Board board;
    REQUIRE(board.placeShip(
        4, 4,
        ShipType::TwoDeck,
        Direction::Horizontal
    ));

    REQUIRE(board.shoot(4, 4) == ShotResult::Hit);

    REQUIRE(board.shoot(4, 4) == ShotResult::AlreadyShot);

    REQUIRE(board.shoot(4, 5) == ShotResult::Sunk);
}

TEST_CASE("Miss and invalid shots") {
    Board board;

    REQUIRE(board.shoot(0, 0) == ShotResult::Miss);

    REQUIRE(board.shoot(0, 0) == ShotResult::AlreadyShot);

    REQUIRE(board.shoot(10, 0) == ShotResult::OutOfBounds);

    REQUIRE(board.shoot(0, 10) == ShotResult::OutOfBounds);
}