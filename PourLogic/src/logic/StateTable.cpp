#include "StateTable.h"
//hashmap
StateTable::StateTable(int capacity){
    if(capacity < 1){
        capacity = 1;
    }
    this->capacity = capacity;
    storage = new StateEntry*[capacity];
    for(int i = 0; i < capacity; i++){
        storage[i] = nullptr;
    }
}

StateTable::~StateTable(){
    //"free()"
    for(int i = 0; i < capacity; i++){
        StateEntry* p = storage[i];
        while(p != nullptr){
            StateEntry* next = p->next;
            delete p;
            p = next;
        }
    }
    delete[] storage;
}


int StateTable::hash(const std::string& key) const{
    unsigned long h = 0;
    for(char c : key){
        //hash function
        h = h * 31 + (unsigned char)c;
    }
    return (int)(h % capacity);
}

bool StateTable::insert(const std::string& key, const std::string& parentKey, int from, int to){
    if(contains(key)){
        return false;   //duplicate, already visited
    }
    //load factor 1: when there are as many entries as storage, grow
    if(count >= capacity){
        rehash();
    }
    //add to the front of the bucket's list, like insertPassword() did
    int i = hash(key);
    StateEntry* entry = new StateEntry{key, parentKey, from, to, storage[i]};
    storage[i] = entry;
    count++;
    return true;
}

const StateEntry* StateTable::search(const std::string& key) const{
    StateEntry* p = storage[hash(key)];
    while(p != nullptr){
        if(p->key == key){
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

//helpers
bool StateTable::contains(const std::string& key) const{
    return search(key) != nullptr;
}

int StateTable::size() const{
    return count;
}

//doubles storage. a bit more "time consuming" than in java
void StateTable::rehash(){
    int oldCapacity = capacity;

    StateEntry** oldBuckets = storage;
    //double capacity
    capacity = oldCapacity * 2;
    //new instance so we can clean up the original storage without messing up the reference of the oldbuckets
    storage = new StateEntry*[capacity];
        for(int i = 0; i < capacity; i++){
            storage[i] = nullptr;
        }

        //copy back
        for(int i = 0; i < oldCapacity; i++){
            StateEntry* p = oldBuckets[i];
        while(p != nullptr){
            StateEntry* next = p->next;
            int index = hash(p->key);
            p->next = storage[index];
            storage[index] = p;
            p = next;
        }
    }
    //clear so no memeory leak
    delete[] oldBuckets;
}
