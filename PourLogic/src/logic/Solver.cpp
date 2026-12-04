#include "Solver.h"
#include "ArrayQueue.h"
#include "StateTable.h"
#include <string>
#include <vector>
#include <algorithm>


//helpers

//the original string to currBoard ("bb|rr" format)
static Board boardFromKey(const std::string& key, int capacity, int numTub){
    std::vector<std::string> orig;
    std::string currTubeString = "";
    for(char c : key){
        if(c == '|'){
            orig.push_back(currTubeString);
            //reset it
            currTubeString = "";
        }
        else{
            //append
            currTubeString += c;
        }
    }
    Board currBoard(capacity, numTub);
    currBoard.loadLevel(orig);

    return currBoard;
}

static void rebuildMoves(const StateTable& visited, std::string key, const std::string& startKey, std::vector<Move>& moves){

    while(key != startKey){
        const StateEntry* ent = visited.search(key);

        Move move;
        //copy the moves
        move.from = ent->from;
        move.to = ent->to;
        moves.push_back(move);

        key = ent->parentKey;
    }

    std::reverse(moves.begin(), moves.end());
}


//MAIN solver algorithm
bool Solver::solve(const Board& start, std::vector<Move>& moves){
    //clear evertyhing, solves the current board. tho the "solve from current board" and etc will be handled in the game file (from current or start)
    moves.clear();
    if(start.isSolved()){
        return true;
    }
    int numTub = start.getNumberOfTubes();
    int cap = start.getCapacity();
    std::string key = start.toKey();

    ArrayQueue<std::string> queue;
    StateTable visited;

    //add orig
    visited.insert(key,"", -1, -1);
    queue.enqueue(key);

    while(!queue.isEmpty()){

        //start with ""
        std::string currKey;
        queue.dequeue(currKey);

        Board currBoard = boardFromKey(currKey, cap, numTub);

        for(int i = 0; i < numTub ; i++){
            //every possible from
            for(int j = 0; j < numTub; j++){
                //ebery possible to

                if(currBoard.canPour(i, j) == false){
                    continue;
                }

                Board next = currBoard;
                next.pour(i, j);
                std::string toNextKey = next.toKey();
               
                //insert returns false if the hashmap already contains it
                if(!visited.insert(toNextKey, currKey, i, j)){
                   continue; 
                }

                if(next.isSolved()){
                    rebuildMoves(visited, toNextKey, key, moves);
                    return true;
                }

                queue.enqueue(toNextKey);

            

            }
        }
    
    }
    //can't be solved.
    return false;
}


