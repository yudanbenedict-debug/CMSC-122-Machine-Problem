#pragma once
#include <string>


struct StateEntry{
    //the board
    std::string key;         
     //the board it came from. in a sense, the parent node
    std::string parentKey;  
    //the pour
    int from;                
    int to;
    //next entry in the same bucket
    StateEntry* next;        
};

class StateTable{
    private:
    StateEntry** storage;    //each bucket is a linked list of entries
    int capacity;            //number of buckets
    int count = 0;           //number of entries

    int hash(const std::string& key) const;
    void rehash();

    public:
    //constructor
    StateTable(int capacity = 1024);
    //destr
    ~StateTable();

    //copying would make two tables share (and both delete) the same entries,
    //so copying is turned off
    StateTable(const StateTable&) = delete;
    StateTable& operator=(const StateTable&) = delete;

    //adds a board. returns false (and adds nothing) if it's already in the table.
    bool insert(const std::string& key, const std::string& parentKey, int from, int to);
    //returns the entry, or nullptr if the board isn't in the table
    const StateEntry* search(const std::string& key) const;
    bool contains(const std::string& key) const;
    int size() const;
};
