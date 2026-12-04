#include "Solver.h"
#include "ArrayQueue.h"
#include "StateTable.h"
#include <algorithm>
#include <string>
#include <vector>

//The BFS is the same algorithm as my Lab 9 Graph.BFS(), rewritten in C++ for the puzzle:
//  - a "vertex" is a board, stored as its key string (Board::toKey())
//  - a vertex's "neighbors" are the boards one valid pour away
//  - boolean visited[] became a StateTable, because boards aren't numbered 0..n-1,
//    and it also remembers each board's parent so the moves can be rebuilt

//turns a key like "rgb|br|||" back into a board.
//the queue stores keys instead of whole boards, which uses less memory.
static Board boardFromKey(const std::string& key, int capacity, int numberOfTubes){
    std::vector<std::string> layout;
    std::string tube = "";
    for(char c : key){
        if(c == '|'){
            layout.push_back(tube);
            tube = "";
        }
        else{
            tube += c;
        }
    }
    Board board(capacity, numberOfTubes);
    board.loadLevel(layout);
    return board;
}

//follows the parent links from the solved board back to the start
static void rebuildMoves(const StateTable& visited, const std::string& solvedKey,
                         const std::string& startKey, std::vector<Move>& moves){
    std::string key = solvedKey;
    while(key != startKey){
        const StateEntry* entry = visited.search(key);
        moves.push_back({entry->from, entry->to});
        key = entry->parentKey;
    }
    //collected from the end back to the start, so flip it
    std::reverse(moves.begin(), moves.end());
}

bool solve(const Board& start, std::vector<Move>& moves){
    moves.clear();
    if(start.isSolved()){
        return true;
    }

    const int numberOfTubes = start.getNumberOfTubes();
    const int capacity = start.getCapacity();
    const std::string startKey = start.toKey();

    ArrayQueue<std::string> queue;
    StateTable visited;

    //mark it visited once its in the queue so it doesnt get added twice (same as lab 9)
    visited.insert(startKey, "", -1, -1);
    queue.enqueue(startKey);

    while(!queue.isEmpty()){
        std::string currentKey;
        queue.dequeue(currentKey);
        Board current = boardFromKey(currentKey, capacity, numberOfTubes);

        //try every pour = visit every neighbor
        for(int from = 0; from < numberOfTubes; from++){
            for(int to = 0; to < numberOfTubes; to++){
                if(!current.canPour(from, to)){
                    continue;
                }
                Board next = current;
                next.pour(from, to);
                std::string nextKey = next.toKey();

                //insert() returns false if the board was already visited
                if(!visited.insert(nextKey, currentKey, from, to)){
                    continue;
                }
                //BFS goes 1 pour away, then 2, then 3..., so the first solved board is the shortest
                if(next.isSolved()){
                    rebuildMoves(visited, nextKey, startKey, moves);
                    return true;
                }
                queue.enqueue(nextKey);
            }
        }
    }
    return false;   //every reachable board was checked, none are solved
}
