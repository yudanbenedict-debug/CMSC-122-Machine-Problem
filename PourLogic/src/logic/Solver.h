#pragma once
#include "Board.h"
#include <vector>

//one pour: tube index -> tube index
struct Move{
    int from;
    int to;
};
class Solver{
public:
static bool solve(const Board& start, std::vector<Move>& moves);
};

