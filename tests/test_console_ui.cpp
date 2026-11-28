#include "catch.hpp"
#include "ConsoleUI.h"
#include "FleetPlacement.h"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {
// Feed keystrokes to the game and collect its output for one test.
class TestConsole {
    std::istringstream input;
    std::ostringstream output;
    std::streambuf* oldInput;
    std::streambuf* oldOutput;

public:
    explicit TestConsole(const std::string& keys)
        : input(keys), oldInput(std::cin.rdbuf(input.rdbuf())),
          oldOutput(std::cout.rdbuf(output.rdbuf())) {}

    ~TestConsole() {
        std::cin.rdbuf(oldInput);
        std::cout.rdbuf(oldOutput);
    }

    std::string text() const { return output.str(); }
};
}

TEST_CASE("Lowercase coordinates and the two opposite corners are valid") {
    ConsoleUI ui(true);
    Coordinate first{}, last{};
    {
        TestConsole console("a1\nj10\n");
        first = ui.readCoordinates();
        last = ui.readCoordinates();
    }
    REQUIRE(first.row == 0);
    REQUIRE(first.col == 0);
    REQUIRE(last.row == 9);
    REQUIRE(last.col == 9);
}

TEST_CASE("Invalid coordinates are skipped until a valid target arrives") {
    ConsoleUI ui(true);
    Coordinate target{};
    {
        TestConsole console("\nK5\nA0\nA01\nJ11\nA!\nB7\n");
        target = ui.readCoordinates();
    }
    REQUIRE(target.row == 6);
    REQUIRE(target.col == 1);
}

TEST_CASE("R during shooting cannot restart placement or consume a turn") {
    ConsoleUI ui(true);
    Coordinate target{};
    {
        TestConsole console("R\nC4\n");
        target = ui.readCoordinates();
    }
    REQUIRE(target.row == 3);
    REQUIRE(target.col == 2);
}

TEST_CASE("A bad direction can be corrected with lowercase v") {
    ConsoleUI ui(true);
    Direction direction{};
    {
        TestConsole console("X\nv\n");
        direction = ui.readDirection();
    }
    REQUIRE(direction == Direction::Vertical);
}

TEST_CASE("Closing input while choosing a target reports an error") {
    ConsoleUI ui(true);
    auto readFromClosedInput = [&ui] {
        TestConsole console("");
        return ui.readCoordinates();
    };
    REQUIRE_THROWS_AS(readFromClosedInput(), std::runtime_error);
}

TEST_CASE("Restarting manual placement removes the previous fleet") {
    FleetPlacement placement;
    ConsoleUI ui(true);
    Board board;
    {
        // Start at J1, restart, then place the full fleet elsewhere.
        TestConsole console("J1\nV\nR\n"
                            "A1\nH\nA3\nH\nA5\nH\nA7\nH\nA9\nH\nF1\nV\n"
                            "F4\nF6\nF8\nF10\n\n");
        placement.placeManually(board, ui);
    }
    REQUIRE(board.shoot(0, 9) == ShotResult::Miss);
    REQUIRE(board.shoot(0, 0) == ShotResult::Hit);
    REQUIRE(board.shoot(9, 5) == ShotResult::Sunk);
}

TEST_CASE("Enemy view hides intact decks but shows hits and misses") {
    Board board;
    ConsoleUI ui(true);
    REQUIRE(board.placeShip(0, 0, ShipType::TwoDeck, Direction::Horizontal));
    REQUIRE(board.shoot(0, 0) == ShotResult::Hit);
    REQUIRE(board.shoot(0, 2) == ShotResult::Miss);
    std::string ownView, enemyView;
    {
        TestConsole console("");
        ui.drawBoard(board, true);
        ownView = console.text();
    }
    {
        TestConsole console("");
        ui.drawBoard(board, false);
        enemyView = console.text();
    }
    REQUIRE(ownView.find("X # o") != std::string::npos);
    REQUIRE(enemyView.find("X . o") != std::string::npos);
    REQUIRE(enemyView.find('#') == std::string::npos);
}
