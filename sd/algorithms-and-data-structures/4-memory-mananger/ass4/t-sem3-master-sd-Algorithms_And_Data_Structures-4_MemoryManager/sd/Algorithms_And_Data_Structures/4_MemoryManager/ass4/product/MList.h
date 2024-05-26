#pragma once
class MList
{
public:
    typedef struct ITEM
    {
        struct ITEM *next = 0;
        int _addr;
        int _size;
        ITEM(int addr, int size)
        {
            _addr = addr;
            _size = size;
        }
    } ITEM;
protected:
    ITEM *head;
    ITEM *tail;

public:
    MList();
    virtual ~MList(); 
    void addItem(int addr, int size);
    void removeItem(int addr);
    ITEM *findItem(int addr);
    void mergeAdjacentFreeBlocks(); 
    void cleanList();
    ITEM *getHead()  { return head; } 
    ITEM *getTail()  { return tail; } 

};
