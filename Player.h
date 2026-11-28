//
// Created by vanog on 19.11.2026.
//

#ifndef SEM_PLAYER_H
#define SEM_PLAYER_H
#include <string>

#include "Board.h"


class Player {

private:
    std::string name;
    Board board;
public:


    explicit Player(const std::string &name);

    const std::string& getName() const;

    Board& getBoard();
    const Board& getBoard() const;
};


#endif //SEM_PLAYER_H
