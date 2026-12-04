#pragma once
#include <string>
#include <vector>

//what stays after closing the game
struct SaveData{
    //how many levels can be picked in Select Level
    int unlockedLevels = 1;
    //true = unfinished game saved (shows Continue)
    bool hasGame = false;
    int level = 0;
    int moves = 0;
    std::vector<std::string> layout;
};

//false if there's no save file yet
bool loadSave(SaveData& data);
void writeSave(const SaveData& data);
