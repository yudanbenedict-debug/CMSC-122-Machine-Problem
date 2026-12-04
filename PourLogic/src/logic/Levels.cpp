#include "Levels.h"

//every level here was checked with the BFS solver, so they are all solvable
const std::vector<Level>& getLevels(){
    static const std::vector<Level> levels = {
        {4, {"rgbr", "gbrg", "brgb", "", ""}},                                   //3 colors
        {4, {"bbrg", "bggr", "rbrg", "", ""}},                                   //3 colors
        {4, {"yyrg", "rrgb", "ygrb", "ygbb", "", ""}},                           //4 colors
        {4, {"ypgy", "ryyp", "bgpg", "rbgb", "rrbp", "", ""}},                   //5 colors
        {4, {"rgyo", "orop", "bygo", "bbyp", "ggpb", "yprr", "", ""}},           //6 colors
    };
    return levels;
}

std::string colorName(char color){
    switch(color){
        case 'r': return "Red";
        case 'g': return "Green";
        case 'b': return "Blue";
        case 'y': return "Yellow";
        case 'p': return "Purple";
        case 'o': return "Orange";
        default:  return "?";
    }
}
