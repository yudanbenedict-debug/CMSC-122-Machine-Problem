#include "Board.h"
#include "Tube.h"
#include <vector>
#include <string>
#include <iostream>

    Board::Board(int capacity, int numberOfTubes)
    : tubes(numberOfTubes, Tube(capacity)),
    numberOfTubes(numberOfTubes),
    tubesCapacity(capacity) {}

    bool Board::loadLevel(const std::vector<std::string>& layout){
        //check everything first so a bad layout doesn't leave a half-loaded board
        if((int)layout.size() != numberOfTubes){
            return false;
        }
        for(const std::string& tube : layout){
            if((int)tube.size() > tubesCapacity){
                return false;
            }
        }
        //reset to empty tubes, then fill bottom to top
        tubes.assign(numberOfTubes, Tube(tubesCapacity));
        for(int i = 0; i < numberOfTubes; i++){
            for(char color : layout.at(i)){
                tubes.at(i).push(color);
            }
        }
        return true;
    }

    bool Board::canPour(int fromTube, int toTube) const{
        const Tube& fTube = tubes.at(fromTube);
        const Tube& tTube = tubes.at(toTube);
        return (tTube.isEmpty() || fTube.peek() == tTube.peek()) && tTube.hasFreeSpace() && !fTube.isEmpty() && (fromTube != toTube);
           
    }
    void Board::pour(int from, int to) {
        if (!canPour(from, to)) {
            return;
        }
        char color = tubes.at(from).peek();   //remember the color we started with
        while (!tubes.at(from).isEmpty()
               && tubes.at(from).peek() == color
               && !tubes.at(to).isFull()) {
            tubes.at(from).pop();
            tubes.at(to).push(color);   
        }
    }
    bool Board::isSolved() const{
       //consider we store the numberofTUbes
       for(int i = 0; i < numberOfTubes; i++){
            if(!tubes.at(i).isSolved()){
                return false;
            }
       }
       return true;
    }
    void Board::print() const{
        //quick debug view: one tube per line, bottom to top, '.' = free slot
        for(int i = 0; i < numberOfTubes; i++){
            std::cout << i << ": [";
            for(char color : tubes.at(i).getColors()){
                std::cout << color;
            }
            for(int j = 0; j < tubes.at(i).freeSpace(); j++){
                std::cout << '.';
            }
            std::cout << "]\n";
        }
    }

    //solver/gui getter helpers
    int Board::getNumberOfTubes() const{
        return numberOfTubes;
    }
    int Board::getCapacity() const{
        return tubesCapacity;
    }
    const Tube& Board::getTube(int index) const{
        return tubes.at(index);
    }

    //realllllyy important!
    std::string Board::toKey() const{
        std::string key;
        for(int i = 0; i < numberOfTubes; i++){
            for(char color : tubes.at(i).getColors()){
                key += color;
            }
            key += '|';   
            //separator so "rr|bb" != "r|rbb"
        }
        return key;
    }
    std::vector<std::string> Board::toLayout() const{
        std::vector<std::string> layout;
        for(int i = 0; i < numberOfTubes; i++){
            const std::vector<char>& colors = tubes.at(i).getColors();
            layout.push_back(std::string(colors.begin(), colors.end()));
        }
        return layout;
    }
