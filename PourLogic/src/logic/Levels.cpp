#include "Levels.h"

//all checked with the solver
const std::vector<Level>& getLevels(){
    static const std::vector<Level> levels = {
        {4, {"rgbr", "gbrg", "brgb", "", ""}},
        {4, {"bbrg", "bggr", "rbrg", "", ""}},
        {4, {"yyrg", "rrgb", "ygrb", "ygbb", "", ""}},
        {4, {"ypgy", "ryyp", "bgpg", "rbgb", "rrbp", "", ""}},
        {4, {"rgyo", "orop", "bygo", "bbyp", "ggpb", "yprr", "", ""}},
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
