#ifndef HEAP_H
#define HEAP_H

#include "../ArrayList/ArrayList.h"
#include <stdexcept>
#include <string>

class Heap{
private:
    ArrayList<int> heap;
    bool maxMode = false;
    
    void swapValues(int index1, int index2);
    void heapifyUp(int index); 
    void heapifyDown(int index); // For Min-Heap
    void maxHeapifyUp(int index);  
    void maxHeapifyDown(int index); // For Max-Heap
    void rebuildHeap();

public:
    Heap();
    void enqueue(int value);          
    int dequeueMin();                  
    int peekMin() const;             

    void enqueueMax(int value);       
    int dequeueMax();                  
    int peekMax() const;               

    // Utility methods - now return strings for TUI
    std::string toStringMinHeap() const;       // Display as Min-Heap
    std::string toStringMaxHeap() const;       // Display as Max-Heap
    bool isEmpty() const;
    int getSize() const;
    void clear();
    void toggleMode();
    bool isMaxMode() const;
};

#endif // HEAP_H