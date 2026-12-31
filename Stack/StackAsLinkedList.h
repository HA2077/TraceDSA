#ifndef STACKASLINKEDLIST_H
#define STACKASLINKEDLIST_H

#include <stdexcept>
#include <string>

struct SNode{
    int data;
    SNode* next;
};

class StackAsLinkedList{
private:
    SNode* head = nullptr;
    int top = -1;
    int stacksize = 0;
public:
    StackAsLinkedList() = default;
    ~StackAsLinkedList() { clear(); }
    StackAsLinkedList(const StackAsLinkedList&) = delete;
    StackAsLinkedList& operator=(const StackAsLinkedList&) = delete;
    void push(int value);
    void pop();
    int peek();
    void clear();
    std::string toString() const;
};

#endif // STACKASLINKEDLIST_H