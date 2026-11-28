//
// Created by vanog on 23.11.2026.
//

#include "ComputerAI.h"

#include <stdexcept>
#include <vector>

ComputerAI::ComputerAI(): generator(std::random_device{}()) {
}

Coordinate ComputerAI::chooseShot(const Board &board) {
    const std::vector<Coordinate> available = board.getUnshotCoordinates();

    if (available.empty()) {
        throw std::runtime_error("No available targets");
    }

    std::uniform_int_distribution<std::size_t> distribution(0, available.size() - 1);
    return available[distribution(generator)];
}
