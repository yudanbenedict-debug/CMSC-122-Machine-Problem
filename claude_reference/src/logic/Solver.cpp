#include "Solver.h"
#include <queue>
#include <unordered_map>
#include <string>
#include <algorithm>

//what the hash map remembers about each visited state
struct Parent{
    std::string prevKey;   //key of the board we came from ("" for the start)
    Move move;             //the pour that got us here
};

bool solve(const Board& start, std::vector<Move>& moves){
    moves.clear();
    if(start.isSolved()){
        return true;
    }

    const std::string startKey = start.toKey();
    const int n = start.getNumberOfTubes();

    std::queue<Board> q;
    std::unordered_map<std::string, Parent> visited;

    q.push(start);
    //mark visited when PUSHING, so the same state never sits in the queue twice
    visited[startKey] = {"", {-1, -1}};

    while(!q.empty()){
        Board current = q.front();
        q.pop();
        const std::string currentKey = current.toKey();

        //try every possible pour from this state
        for(int from = 0; from < n; from++){
            for(int to = 0; to < n; to++){
                if(!current.canPour(from, to)){
                    continue;
                }
                Board next = current;          //copy, then pour on the copy
                next.pour(from, to);
                const std::string nextKey = next.toKey();

                if(visited.count(nextKey)){
                    continue;                  //already seen this board
                }
                visited[nextKey] = {currentKey, {from, to}};

                if(next.isSolved()){
                    //walk parent links back to the start, then flip the order
                    std::string key = nextKey;
                    while(key != startKey){
                        const Parent& p = visited.at(key);
                        moves.push_back(p.move);
                        key = p.prevKey;
                    }
                    std::reverse(moves.begin(), moves.end());
                    return true;
                }
                q.push(next);
            }
        }
    }
    return false;   //queue ran dry: every reachable state checked, none solved
}
