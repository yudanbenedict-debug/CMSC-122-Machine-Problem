#include "SaveFile.h"
#include <fstream>

//plain text so it's easy to open and check:
//  unlocked 3
//  game 1
//  level 0
//  moves 4
//  tubes 5
//  rgbr        <- one tube per line, bottom to top, "-" = empty tube
static const char* SAVE_PATH = "pourlogic_save.txt";

bool loadSave(SaveData& data){
    std::ifstream in(SAVE_PATH);
    if(!in){
        return false;
    }
    SaveData loaded;
    std::string label;
    int tubeCount = 0;
    in >> label >> loaded.unlockedLevels;
    in >> label >> loaded.hasGame;
    in >> label >> loaded.level;
    in >> label >> loaded.moves;
    in >> label >> tubeCount;
    for(int i = 0; i < tubeCount; i++){
        std::string tube;
        in >> tube;
        loaded.layout.push_back(tube == "-" ? "" : tube);
    }
    if(!in){
        return false;   //broken file: ignore it
    }
    data = loaded;
    return true;
}

void writeSave(const SaveData& data){
    std::ofstream out(SAVE_PATH);
    out << "unlocked " << data.unlockedLevels << "\n";
    out << "game " << data.hasGame << "\n";
    out << "level " << data.level << "\n";
    out << "moves " << data.moves << "\n";
    out << "tubes " << data.layout.size() << "\n";
    for(const std::string& tube : data.layout){
        out << (tube.empty() ? "-" : tube) << "\n";
    }
}
