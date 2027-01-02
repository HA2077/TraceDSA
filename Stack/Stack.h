#ifndef STACK_H
#define STACK_H

#include <stdexcept>
#include "../ArrayList/ArrayList.h"
#include <string>

class Stack{
private:
    ArrayList<int> stack;
public:
    void push(int value);
    void pop();
    int peek();
    void clear();
    std::string toString() const;
};

#endif // STACK_H