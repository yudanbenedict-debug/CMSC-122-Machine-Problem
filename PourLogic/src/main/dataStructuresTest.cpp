#include <iostream>
#include <string>
#include "../logic/ArrayQueue.h"
#include "../logic/StateTable.h"

//tests my ArrayQueue and StateTable on their own, before the solver uses them
int main(){
    std::cout << "=== ArrayQueue ===\n";
    ArrayQueue<int> queue(4);   //small on purpose so it has to wrap around and grow
    int value = 0;
    std::cout << "empty at start? " << queue.isEmpty() << " (expect 1)\n";
    std::cout << "dequeue on empty works? " << queue.dequeue(value) << " (expect 0)\n";

    queue.enqueue(1);
    queue.enqueue(2);
    queue.enqueue(3);
    queue.dequeue(value);
    std::cout << "first out: " << value << " (expect 1)\n";
    //wraps around the end of the array, then goes past capacity 4 so it has to grow
    queue.enqueue(4);
    queue.enqueue(5);
    queue.enqueue(6);
    queue.enqueue(7);
    std::cout << "size: " << queue.size() << " (expect 6)\n";
    std::cout << "order out: ";
    while(queue.dequeue(value)){
        std::cout << value << " ";
    }
    std::cout << "(expect 2 3 4 5 6 7)\n";

    std::cout << "\n=== StateTable ===\n";
    StateTable table(2);   //small on purpose so it has to rehash
    std::cout << "insert start: " << table.insert("rgb|br||", "", -1, -1) << " (expect 1)\n";
    std::cout << "insert child: " << table.insert("rg|brb||", "rgb|br||", 0, 1) << " (expect 1)\n";
    std::cout << "insert duplicate: " << table.insert("rg|brb||", "x", 9, 9) << " (expect 0)\n";
    for(int i = 0; i < 100; i++){
        table.insert("board" + std::to_string(i), "rgb|br||", i, i);
    }
    std::cout << "size after 100 more: " << table.size() << " (expect 102)\n";

    const StateEntry* child = table.search("rg|brb||");
    std::cout << "child found after rehashing? " << (child != nullptr)
              << ", parent = " << child->parentKey << ", pour = " << child->from << "->" << child->to
              << " (expect 1, rgb|br||, 0->1)\n";
    std::cout << "board57 found? " << table.contains("board57") << " (expect 1)\n";
    std::cout << "missing board found? " << table.contains("nope") << " (expect 0)\n";
}
