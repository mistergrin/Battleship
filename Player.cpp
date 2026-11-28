//
// Created by vanog on 19.11.2026.
//

#include "Player.h"


Player::Player(const std::string& name)
    : name(name)
{}

const std::string &Player::getName() const {
    return name;
}

Board &Player::getBoard() {
    return board;
}

const Board &Player::getBoard() const {
    return board;
}
