#pragma once
#include <stack>
#include <vector>
#include "Board.h"
#include "Solver.h"
#include "SaveFile.h"

//why a pour worked or didn't (the GUI turns this into a message)
enum class PourResult{ Ok, EmptySource, SameTube, FullTarget, WrongColor };

//One play-through of a level: the board, move count, undo history,
//the solver's solution, and saving. No SFML in here, so it can be
//tested in the console just like Board.
class GameSession{
    private:
    //one entry per pour so undo() can go back
    struct HistoryEntry{
        Board before;
        Move move;
        char color;
    };

    int levelIndex = 0;
    Board board;
    int moves = 0;
    std::stack<HistoryEntry> history;

    std::vector<Move> solution;
    int nextStep = 0;                 //first solution step not played yet
    bool showingSolution = false;
    bool usedSolver = false;
    int optimalMoves = 0;

    SaveData save;

    void saveProgress();
    void onSolved();

    public:
    GameSession();

    //--- levels ---
    void startLevel(int index);
    void restart();
    bool hasSavedGame() const;
    //loads the unfinished game from the save file; false if there isn't one
    bool continueSavedGame();
    int getLevelIndex() const;
    int getLevelCount() const;
    int getUnlockedLevels() const;
    bool hasNextLevel() const;

    //--- board ---
    const Board& getBoard() const;
    int getMoves() const;
    bool isSolved() const;

    //--- moves ---
    //only checks, changes nothing
    PourResult checkPour(int from, int to) const;
    //pours if the move is valid, otherwise changes nothing
    PourResult pour(int from, int to);
    //takes back the last pour. false if there's nothing to undo.
    //`undone` and `color` tell the caller what was undone.
    bool undo(Move& undone, char& color);

    //--- solver ---
    //BFS from the current board. false = no solution from here.
    bool findSolution();
    void hideSolution();
    bool isShowingSolution() const;
    const std::vector<Move>& getSolution() const;
    int getNextStep() const;
    //plays the next solution step. false if none are left.
    bool playNextStep();
    bool usedTheSolver() const;
    //shortest solution from the level's ORIGINAL board (set once solved)
    int getOptimalMoves() const;
};
