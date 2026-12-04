#pragma once
#include <string>
#include <vector>

//tube capacity + starting layout (bottom to top)
struct Level{
    int capacity;
    std::vector<std::string> layout;
};

//levels in order, level 1 is from the storyboard
const std::vector<Level>& getLevels();

//color letter -> name for the status bar ('r' -> "Red")
std::string colorName(char color);
