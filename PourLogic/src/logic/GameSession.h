#pragma once
#include <stack>
#include <vector>
#include "Board.h"
#include "Solver.h"
#include "SaveFile.h"

//result of a pour
enum class PourResult{ Ok, EmptySource, SameTube, FullTarget, WrongColor };

//one play-through of a level: board, moves, undo, solution and saving. no SFML
class GameSession{
    private:
    //for undo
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
    //next solution step to play
    int nextStep = 0;
    bool showingSolution = false;
    bool usedSolver = false;
    int optimalMoves = 0;

    SaveData save;

    void saveProgress();
    void onSolved();

    public:
    GameSession();

    //levels
    void startLevel(int index);
    void restart();
    bool hasSavedGame() const;
    //false if there's no saved game
    bool continueSavedGame();
    int getLevelIndex() const;
    int getLevelCount() const;
    int getUnlockedLevels() const;
    bool hasNextLevel() const;

    //board
    const Board& getBoard() const;
    int getMoves() const;
    bool isSolved() const;

    //moves
    //checks only
    PourResult checkPour(int from, int to) const;
    //pours if valid
    PourResult pour(int from, int to);
    //undoes the last pour, false if there's nothing to undo
    bool undo(Move& undone, char& color);

    //solver
    //BFS from the current board, false if there's no solution
    bool findSolution();
    void hideSolution();
    bool isShowingSolution() const;
    const std::vector<Move>& getSolution() const;
    int getNextStep() const;
    //false if no steps are left
    bool playNextStep();
    bool usedTheSolver() const;
    //shortest solution from the level's start
    int getOptimalMoves() const;
};
