//
// Created by vanog on 23.11.2026.
//

#ifndef SEM_COMPUTERAI_H
#define SEM_COMPUTERAI_H


#include "Board.h"
#include <random>
#include "Coordinate.h"

class ComputerAI {
private:
    std::mt19937 generator;

public:
    ComputerAI();

    Coordinate chooseShot(const Board& board);
};
#endif //SEM_COMPUTERAI_H
