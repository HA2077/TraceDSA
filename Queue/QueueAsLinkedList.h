#ifndef QUEUEASLINKEDLIST_H
#define QUEUEASLINKEDLIST_H

#include <stdexcept>
#include <string>

struct LNode{
    int data;
    LNode* next;
};

class QueueAsLinkedList{
private:
    LNode* head;
    int listSize = 0;
public:
    QueueAsLinkedList();
    ~QueueAsLinkedList() { clear(); }
    QueueAsLinkedList(const QueueAsLinkedList&) = delete;
    QueueAsLinkedList& operator=(const QueueAsLinkedList&) = delete;
    void Enqueue(int value);
    void Dequeue();
    void clear();
    std::string toString() const;
};

#endif // QUEUEASLINKEDLIST_H