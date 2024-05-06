#ifndef MYSTACK_H
#define MYSTACK_H

#include <cstddef> // For std::size_t
struct Node {
    void* data;
    Node* next;

    //Node() : data(data), next(next) {}
    /*
    Node(void * obj, size_t objSize) 
        : data(new char[objSize])
        , next(nullptr)
    {
        memcpy(data, obj, objSize);
    }
    ~Node() { delete[] static_cast<char *>(data);}
    */
};

class MyStack
{
public:
    // Constructor: Creates a stack with the specified item size
    MyStack(std::size_t objsize);
    MyStack() = delete;

    ~MyStack();

    bool IsEmpty();

    int myStackPush(void *obj);

    // Pops an element from the stack
    int myStackPop(void *obj);

    // Returns the number of elements in the stack
    std::size_t myStackNoOfElem();

private:
    
    std::size_t itemSize; // Size of each object in bytes
    std::size_t numElem;  // Number of elements in the stack
    Node *top = nullptr;
};

#endif // MYSTACK_H
