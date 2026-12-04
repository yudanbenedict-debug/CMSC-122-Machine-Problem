#pragma once
#include "Board.h"
#include <vector>

//one pour: tube index -> tube index
struct Move{
    int from;
    int to;
};

//BFS from the given board.
//returns true and fills `moves` with the shortest solution (empty if already solved).
//returns false if the board can't be solved.
bool solve(const Board& start, std::vector<Move>& moves);
