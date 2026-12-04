#pragma once
#include <string>
#include <vector>

//everything that survives closing the game
struct SaveData{
    int unlockedLevels = 1;              //how many levels can be picked in Select Level
    bool hasGame = false;                //true = there's an unfinished game (shows "Continue")
    int level = 0;                       //index of the unfinished level
    int moves = 0;
    std::vector<std::string> layout;     //latest board configuration
};

//returns false if there's no save file yet (data is left as defaults)
bool loadSave(SaveData& data);
void writeSave(const SaveData& data);
