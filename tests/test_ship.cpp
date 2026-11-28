//
// Created by vanog on 23.11.2026.
//

#include "catch.hpp"
#include "Ship.h"


TEST_CASE("Ship length is correct") {
    Ship ship(ShipType::ThreeDeck);

    REQUIRE(ship.getLength() == 3);
}

TEST_CASE("Ship sinks after all hits") {
    Ship ship(ShipType::TwoDeck);
    REQUIRE_FALSE(ship.isSunk());

    ship.hit();
    REQUIRE_FALSE(ship.isSunk());

    ship.hit();
    REQUIRE(ship.isSunk());
}

TEST_CASE("Ship handles extra hits") {
    Ship ship(ShipType::OneDeck);

    ship.hit();
    ship.hit();

    REQUIRE(ship.isSunk());
}

TEST_CASE("Ship types have correct lengths") {

    SECTION("One deck") {
        Ship ship(ShipType::OneDeck);
        REQUIRE(ship.getLength() == 1);
    }

    SECTION("Two decks") {
        Ship ship(ShipType::TwoDeck);
        REQUIRE(ship.getLength() == 2);
    }

    SECTION("Three decks") {
        Ship ship(ShipType::ThreeDeck);
        REQUIRE(ship.getLength() == 3);
    }

    SECTION("Four decks") {
        Ship ship(ShipType::FourDeck);
        REQUIRE(ship.getLength() == 4);
    }
}

TEST_CASE("Four deck ship sinks only after four hits") {
    Ship ship(ShipType::FourDeck);

    REQUIRE_FALSE(ship.isSunk());

    for (int i = 0; i < 3; ++i) {
        ship.hit();
        REQUIRE_FALSE(ship.isSunk());
    }
    ship.hit();
    REQUIRE(ship.isSunk());
}

TEST_CASE("Ships maintain independent state") {
    Ship first(ShipType::OneDeck);
    Ship second(ShipType::OneDeck);

    first.hit();

    REQUIRE(first.isSunk());
    REQUIRE_FALSE(second.isSunk());
}