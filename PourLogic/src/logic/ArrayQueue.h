#pragma once

//template so it can be used by everything without being specified of its "functionallity" and since its also required as a .h (interface at most, tho everything is already defined inside so idk)
template <typename E>
class ArrayQueue{
    private:
    //standard array queue variables
    E* elems;
    int capacity;
    int firstElem = 0;
    int lastElem = 0;
    int count = 0;

    //resizing, has an almost similar logic to rehashing
    void resize(){
        int newCapacity = capacity * 2;
        E* bigger = new E[newCapacity];
        for(int i = 0; i < count; i++){
            bigger[i] = elems[(firstElem + i) % capacity];
        }
        delete[] elems;
        elems = bigger;
        capacity = newCapacity;
        firstElem = 0;
        lastElem = count;
    }

    public:
    //constructor
    ArrayQueue(int capacity = 16){
        if(capacity < 1){
            capacity = 1;
        }
        this->capacity = capacity;
        elems = new E[capacity];
    }
    //dstr
    ~ArrayQueue(){
        delete[] elems;
    }

    //copying a queue would make two queues share (and both delete) the same array,
    //so copying is turned off
    ArrayQueue(const ArrayQueue&) = delete;
    ArrayQueue& operator=(const ArrayQueue&) = delete;

    //standard enqueue
    void enqueue(const E& e){
        if(count == capacity){
            resize();
        }
        elems[lastElem] = e;
        lastElem = (lastElem + 1) % capacity;
        count++;
    }

    //bool since c++ can't return "nullptr" as null for variables that aren't pointers
    bool dequeue(E& out){
        if(isEmpty()){
            return false;
        }
        out = elems[firstElem];
        elems[firstElem] = E();   //same as setting it to null in Java
        firstElem = (firstElem + 1) % capacity;
        count--;
        return true;
    }

    //top
    bool first(E& out) const{
        if(isEmpty()){
            return false;
        }
        out = elems[firstElem];
        return true;
    }

    bool isEmpty() const{
        return count == 0;
    }

    int size() const{
        return count;
    }
};
