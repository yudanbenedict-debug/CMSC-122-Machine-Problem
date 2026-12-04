#include <iostream>
#include <stdexcept>
#include "../gui/Game.h"

int main(){
    try{
        Game game;
        game.run();
    }
    catch(const std::exception& error){
        std::cerr << "Error: " << error.what() << std::endl;
        return 1;
    }
    return 0;
}
