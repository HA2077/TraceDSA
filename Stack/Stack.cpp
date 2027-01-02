#include "../ArrayList/ArrayList.h"
#include "Stack.h"

/*
MADE BY: HA
This module implements the Stack (INT NUMBERS ONLY) DS using a ArrayList the class got 3 methods:
1. push: to add an element to the top of the stack.
2. pop: to remove the top element from the stack.
3. peek: to return the top element without removing it.
4. toString: to return a string representation of the stack (for TUI).
(LIFO)
*/

void Stack::push(int value){
    stack.add(value);
}

void Stack::pop(){
    if (stack.isEmpty())
        throw std::underflow_error("Cannot pop from empty stack");

    stack.remove(stack.getSize() - 1);
}

int Stack::peek(){
    if (stack.isEmpty())
        throw std::underflow_error("Cannot peek from empty stack");
    return stack.get(stack.getSize() - 1);
}

void Stack::clear(){
    stack.clear();
}

std::string Stack::toString() const {
    int size = stack.getSize();
    if (size == 0)
        return "Stack: [empty]";
    
    std::string result = "Stack: [";
    for (int i = 0;i < size;++i){
        result += std::to_string(stack.get(i));
        if (i < size - 1)
            result += " ";
    }
    result += "]";
    return result;
}