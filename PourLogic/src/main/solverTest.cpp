#include <iostream>
#include <string>
#include <vector>
#include "../logic/Board.h"
#include "../logic/Solver.h"

//runs the solver on a layout, prints the moves, then replays them to double-check
void runTest(const std::string& name, int capacity, const std::vector<std::string>& layout){
    std::cout << "=== " << name << " ===\n";
    Board board(capacity, (int)layout.size());
    if(!board.loadLevel(layout)){
        std::cout << "invalid level\n\n";
        return;
    }
    board.print();

    std::vector<Move> moves;
    if(!Solver::solve(board, moves)){
        std::cout << "no solution\n\n";
        return;
    }
    std::cout << "solved in " << moves.size() << " moves:";
    for(const Move& m : moves){
        std::cout << " " << m.from << "->" << m.to;
        board.pour(m.from, m.to);
    }
    std::cout << "\nreplay solved? " << board.isSolved() << "\n\n";
}

int main(){
    runTest("easy", 4, {"rrbb", "bbrr", "", ""});
    runTest("already solved", 4, {"rrrr", "bbbb", "", ""});
    runTest("no empty tube (stuck)", 2, {"rb", "br"});
    runTest("3 colors", 4, {"rgbr", "bgrg", "brgb", "", ""});
}
