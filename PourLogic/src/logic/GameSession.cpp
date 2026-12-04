#include "GameSession.h"
#include "Levels.h"
#include <algorithm>

GameSession::GameSession()
: board(4, 1) {
    loadSave(save);
}

//================= levels =================

void GameSession::startLevel(int index){
    const Level& level = getLevels().at(index);
    levelIndex = index;
    board = Board(level.capacity, (int)level.layout.size());
    board.loadLevel(level.layout);
    moves = 0;
    history = std::stack<HistoryEntry>();
    hideSolution();
    usedSolver = false;
    saveProgress();
}

void GameSession::restart(){
    startLevel(levelIndex);
}

bool GameSession::hasSavedGame() const{
    return save.hasGame;
}

bool GameSession::continueSavedGame(){
    //copy first: startLevel() saves, which would overwrite the saved board
    SaveData saved = save;
    if(!saved.hasGame || saved.level < 0 || saved.level >= getLevelCount()){
        return false;
    }
    startLevel(saved.level);
    if(board.loadLevel(saved.layout)){
        moves = saved.moves;
    }
    saveProgress();
    return true;
}

int GameSession::getLevelIndex() const{
    return levelIndex;
}
int GameSession::getLevelCount() const{
    return (int)getLevels().size();
}
int GameSession::getUnlockedLevels() const{
    return save.unlockedLevels;
}
bool GameSession::hasNextLevel() const{
    return levelIndex + 1 < getLevelCount();
}

//================= board =================

const Board& GameSession::getBoard() const{
    return board;
}
int GameSession::getMoves() const{
    return moves;
}
bool GameSession::isSolved() const{
    return board.isSolved();
}

//================= moves =================

PourResult GameSession::checkPour(int from, int to) const{
    const Tube& source = board.getTube(from);
    const Tube& target = board.getTube(to);
    if(source.isEmpty()){
        return PourResult::EmptySource;
    }
    if(from == to){
        return PourResult::SameTube;
    }
    if(target.isFull()){
        return PourResult::FullTarget;
    }
    if(!target.isEmpty() && target.peek() != source.peek()){
        return PourResult::WrongColor;
    }
    return PourResult::Ok;
}

PourResult GameSession::pour(int from, int to){
    PourResult result = checkPour(from, to);
    if(result != PourResult::Ok){
        return result;
    }

    //keep the solution in sync: the move either IS the next step, or the solution is now wrong
    if(showingSolution){
        bool isNextStep = nextStep < (int)solution.size()
                          && solution.at(nextStep).from == from
                          && solution.at(nextStep).to == to;
        if(isNextStep){
            nextStep++;
        }
        else{
            hideSolution();
        }
    }

    char color = board.getTube(from).peek();
    history.push({board, {from, to}, color});
    board.pour(from, to);
    moves++;
    saveProgress();
    if(board.isSolved()){
        onSolved();
    }
    return PourResult::Ok;
}

bool GameSession::undo(Move& undone, char& color){
    if(history.empty()){
        return false;
    }
    HistoryEntry last = history.top();
    history.pop();
    board = last.before;
    moves--;
    undone = last.move;
    color = last.color;

    //undoing the last played solution step just moves the playback back one
    if(showingSolution){
        bool wasLastStep = nextStep > 0
                           && solution.at(nextStep - 1).from == undone.from
                           && solution.at(nextStep - 1).to == undone.to;
        if(wasLastStep){
            nextStep--;
        }
        else{
            hideSolution();
        }
    }
    saveProgress();
    return true;
}

//================= solver =================

bool GameSession::findSolution(){
    std::vector<Move> found;
    if(!Solver::solve(board, found)){
        return false;
    }
    solution = found;
    nextStep = 0;
    showingSolution = true;
    usedSolver = true;
    return true;
}

void GameSession::hideSolution(){
    showingSolution = false;
    solution.clear();
    nextStep = 0;
}

bool GameSession::isShowingSolution() const{
    return showingSolution;
}
const std::vector<Move>& GameSession::getSolution() const{
    return solution;
}
int GameSession::getNextStep() const{
    return nextStep;
}

bool GameSession::playNextStep(){
    if(!showingSolution || nextStep >= (int)solution.size()){
        return false;
    }
    Move step = solution.at(nextStep);
    return pour(step.from, step.to) == PourResult::Ok;   //pour() moves nextStep forward
}

bool GameSession::usedTheSolver() const{
    return usedSolver;
}
int GameSession::getOptimalMoves() const{
    return optimalMoves;
}

//================= private =================

//save the latest board after every action (the proposal says so)
void GameSession::saveProgress(){
    save.hasGame = !board.isSolved();
    save.level = levelIndex;
    save.moves = moves;
    save.layout = board.toLayout();
    writeSave(save);
}

void GameSession::onSolved(){
    //optimal = BFS from the ORIGINAL level, not from the current board
    const Level& level = getLevels().at(levelIndex);
    Board start(level.capacity, (int)level.layout.size());
    start.loadLevel(level.layout);
    std::vector<Move> best;
    Solver::solve(start, best);
    optimalMoves = (int)best.size();

    //unlock the next level
    save.unlockedLevels = std::max(save.unlockedLevels, std::min(levelIndex + 2, getLevelCount()));
    save.hasGame = false;
    writeSave(save);
}
