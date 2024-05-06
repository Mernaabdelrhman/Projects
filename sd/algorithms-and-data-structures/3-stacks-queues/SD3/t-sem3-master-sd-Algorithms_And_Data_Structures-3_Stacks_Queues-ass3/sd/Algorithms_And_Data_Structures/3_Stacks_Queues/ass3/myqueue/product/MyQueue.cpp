#include "MyQueue.h"
#include <cstring>

MyQueue::MyQueue(std::size_t itemsize) : itemSize(itemsize)
{
    stackOut = new MyStack(itemsize);
    stackIn = new MyStack(itemsize);
}

MyQueue::~MyQueue()
{
    delete stackOut;
    delete stackIn;
}

int MyQueue::myQueueEnqueue(void *obj)
{
    if (stackOut->myStackPush(obj) != 0)
    {
        return -1;
    }
    return 0;
}

int MyQueue::myQueueDequeue(void *obj)
{
    if (!obj)
    {
        return -1; // Error: obj is null
    }

    if (!stackIn)
    {
        return -1;
    }

    if (stackIn->IsEmpty())
    {
        while (!stackOut->IsEmpty())
        {
            stackOut->myStackPop(obj);
            stackIn->myStackPush(obj);
        }
    }

    if (!stackIn->IsEmpty())
    {
        // Pop from stackIn to dequeue
        stackIn->myStackPop(obj);
        return 0;
    }

    return -1;
}
