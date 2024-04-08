#ifndef __LINKEDLISTH__
#define __LINKEDLISTH__

#include "Item.h"

class LinkedList
{
public:
    LinkedList();

    int addFirst(int value);
    int addLast(int value);
    int addAfter(Item *c_item, int value);
    void showList();
    int getHeadValue();
    Item *getHead() const;
    Item *getTail() const;
    int remFirst();
    int remLast();
    void remAfter(Item *c_item);
    int getTailValue();
    int getSize() const;
    bool isEmpty() const;
    void clean();

private:
    Item *head, *tail;
};

#endif
