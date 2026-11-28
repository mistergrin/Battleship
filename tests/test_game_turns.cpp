#include "catch.hpp"
#include "Game.h"

#include <deque>
#include <string>

namespace {
// Each entry describes one expected shot, in the order it must occur.
struct Shot {
    std::string shooter;
    Coordinate cell;
    ShotResult result;
};

std::deque<Shot> shots;
std::string winner;

Coordinate nextCell(const std::string& shooter) {
    INFO("Who requested the next shot: " << shooter);
    REQUIRE_FALSE(shots.empty());
    REQUIRE(shots.front().shooter == shooter);
    return shots.front().cell;
}

void placeTestFleet(Board& board) {
    REQUIRE(board.placeShip(0, 0, ShipType::TwoDeck, Direction::Horizontal)); // A1-B1
    REQUIRE(board.placeShip(0, 3, ShipType::OneDeck, Direction::Horizontal)); // D1
}

void play(std::deque<Shot> expected, const std::string& expectedWinner) {
    shots.swap(expected);
    winner.clear();
    Game game(true);
    game.run();
    REQUIRE(shots.empty());
    REQUIRE(winner == expectedWinner);
}
}

// These definitions belong only to the test executable. Game and Board are real.
FleetPlacement::FleetPlacement() = default;
void FleetPlacement::placeManually(Board& board, const ConsoleUI&) { placeTestFleet(board); }
void FleetPlacement::placeAutomatically(Board& board) { placeTestFleet(board); }

ComputerAI::ComputerAI() = default;
Coordinate ComputerAI::chooseShot(const Board&) { return nextCell("Computer"); }
Coordinate ConsoleUI::readCoordinates() const { return nextCell("Player"); }

void ConsoleUI::showWelcome() {}
void ConsoleUI::displayBoards(const Board&, const Board&) const {}
void ConsoleUI::waitForEnter() const {}

void ConsoleUI::rememberShot(const std::string& shooter, const Coordinate& cell, ShotResult result) {
    REQUIRE_FALSE(shots.empty());
    const Shot& expected = shots.front();
    CAPTURE(shooter, cell.row, cell.col);
    REQUIRE(shooter == expected.shooter);
    REQUIRE(cell.row == expected.cell.row);
    REQUIRE(cell.col == expected.cell.col);
    REQUIRE(result == expected.result);
    shots.pop_front();
}

void ConsoleUI::displayWinner(const std::string& name) const {
    REQUIRE(shots.empty());
    REQUIRE(winner.empty());
    winner = name;
}

TEST_CASE("Player keeps the turn after a hit, a repeated shot and a non-final sinking", "[turns]") {
    play({
        {"Player", {0, 0}, ShotResult::Hit},
        {"Player", {0, 0}, ShotResult::AlreadyShot},
        {"Player", {0, 1}, ShotResult::Sunk},
        {"Player", {0, 3}, ShotResult::Sunk}
    }, "Player");
}

TEST_CASE("A miss passes the turn in both directions", "[turns]") {
    play({
        {"Player",   {9, 9}, ShotResult::Miss},
        {"Computer", {9, 9}, ShotResult::Miss},
        {"Player",   {0, 0}, ShotResult::Hit},
        {"Player",   {0, 1}, ShotResult::Sunk},
        {"Player",   {0, 3}, ShotResult::Sunk}
    }, "Player");
}

TEST_CASE("Computer keeps shooting after a hit or sinking and can win on its turn", "[turns]") {
    play({
        {"Player",   {9, 9}, ShotResult::Miss},
        {"Computer", {0, 0}, ShotResult::Hit},
        {"Computer", {0, 1}, ShotResult::Sunk},
        {"Computer", {0, 3}, ShotResult::Sunk}
    }, "Computer");
}
