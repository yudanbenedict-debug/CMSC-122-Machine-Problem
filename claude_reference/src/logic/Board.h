#pragma once
#include "Tube.h"
#include <vector>
#include <string>

class Board{
    private:
    std::vector<Tube> tubes;
    //changeable.
    int numberOfTubes;
    int tubesCapacity;
    
    public:
    Board(int capacity, int numberOfTubes);
    //each string is one tube, bottom to top. "" = empty tube.
    //returns false (and changes nothing) if the layout doesn't fit the board.
    bool loadLevel(const std::vector<std::string>& layout);
    //int will be used as the index of the tubes.
    bool canPour(int fromTube, int toTube) const;
    void pour(int from, int to);
    //if all tubes have their top count equivalent to the capacity/size they currently have.
    bool isSolved() const;
    void print() const;

    //--- added for the solver and the GUI ---
    int getNumberOfTubes() const;
    int getCapacity() const;
    //read-only access so the GUI can draw a tube
    const Tube& getTube(int index) const;
    //whole board squashed into one string, used as the hash map key
    std::string toKey() const;
    //board back to the same format loadLevel() takes (used for saving)
    std::vector<std::string> toLayout() const;
};
