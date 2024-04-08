#include "Item.h"

// Constructor
Item::Item(int val) : value(val), next(nullptr) {}

// Getter for value
int Item::getValue() const {
    return value;
}

// Getter for next
Item* Item::getNext() const {
    return next;
}

// Setter for next
void Item::setNext(Item* nextItem) {
    next = nextItem;
}

