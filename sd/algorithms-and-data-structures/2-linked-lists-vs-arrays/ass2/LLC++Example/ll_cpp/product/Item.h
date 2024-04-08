#ifndef __ITEM_H__
#define __ITEM_H__

class Item {
public:
    // Constructor
    Item(int val);

    // Getter and setter methods
    int getValue() const;
    //void setValue(int val);

    Item* getNext() const;
    void setNext(Item* next);
    Item* getHead() const;

private:
    int value;
    Item* next;
};

#endif
