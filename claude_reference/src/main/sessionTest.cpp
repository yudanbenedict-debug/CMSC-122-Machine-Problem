#include <iostream>
#include "../logic/GameSession.h"

//checks the rules + undo + solution playback without opening a window
int main(){
    GameSession session;
    session.startLevel(0);   //rgbr | gbrg | brgb | - | -
    session.getBoard().print();

    std::cout << "\nempty source (4->1) gives EmptySource? "
              << (session.pour(3, 0) == PourResult::EmptySource) << "\n";
    std::cout << "valid pour (1->4) gives Ok? "
              << (session.pour(0, 3) == PourResult::Ok) << "\n";
    std::cout << "wrong color (2->4, g onto r) gives WrongColor? "
              << (session.pour(1, 3) == PourResult::WrongColor) << "\n";
    std::cout << "moves = " << session.getMoves() << " (expect 1)\n";

    Move undone;
    char color;
    std::cout << "\nundo worked? " << session.undo(undone, color)
              << "  (undid " << undone.from + 1 << "->" << undone.to + 1 << ", color " << color << ")\n";
    std::cout << "moves = " << session.getMoves() << " (expect 0)\n";
    std::cout << "undo with nothing left? " << session.undo(undone, color) << " (expect 0)\n";

    std::cout << "\nsolver found a solution? " << session.findSolution()
              << "  steps = " << session.getSolution().size() << "\n";
    while(session.playNextStep()){
    }
    std::cout << "solved after playback? " << session.isSolved()
              << "  moves = " << session.getMoves()
              << "  optimal = " << session.getOptimalMoves() << "\n";
    session.getBoard().print();
}
