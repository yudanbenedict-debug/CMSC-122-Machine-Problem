#pragma once
#include <string>
#include <vector>

//one puzzle: tube capacity + starting layout (each string = one tube, bottom to top)
struct Level{
    int capacity;
    std::vector<std::string> layout;
};

//all levels in play order. Level 1 is the one from the storyboard.
const std::vector<Level>& getLevels();

//color letter -> name for the status bar ('r' -> "Red")
std::string colorName(char color);
