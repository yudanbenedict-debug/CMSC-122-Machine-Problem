#include <iostream>
#include <string>
#include <vector>
#include "../logic/Board.h"

int main(){
    //4 tubes of height 4
    Board board(4, 4);

    std::vector<std::string> level = {"rrbb", "bbrr", "", ""};
    if(!board.loadLevel(level)){
        std::cout << "invalid level" << std::endl;
        return 1;
    }
    std::cout << "start:" << std::endl;
    board.print();

    std::cout << "\npour 0 -> 2 (valid, empty target):" << std::endl;
    std::cout << "canPour: " << board.canPour(0, 2) << std::endl;
    board.pour(0, 2);
    board.print();

    std::cout << "\npour 1 -> 2 (invalid, r onto b):" << std::endl;
    std::cout << "canPour: " << board.canPour(1, 2) << std::endl;

    std::cout << "\npour 1 -> 0 (valid, r onto r):" << std::endl;
    board.pour(1, 0);
    board.print();

    std::cout << "\nbad layout (too many colors in a tube): "
              << board.loadLevel({"rrrrr", "", "", ""}) << std::endl;
    std::cout << "bad layout (wrong tube count): "
              << board.loadLevel({"rrbb", "bbrr"}) << std::endl;

    std::cout << "\nsolved? " << board.isSolved() << std::endl;
    board.loadLevel({"rrrr", "bbbb", "", ""});
    std::cout << "solved board solved? " << board.isSolved() << std::endl;
}
