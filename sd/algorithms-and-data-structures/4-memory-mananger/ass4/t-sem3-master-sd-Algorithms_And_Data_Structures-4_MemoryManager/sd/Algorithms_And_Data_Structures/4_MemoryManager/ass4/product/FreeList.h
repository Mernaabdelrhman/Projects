#pragma once
#include "MList.h"

class FreeList : public MList {
public:
    FreeList() : MList() {}
    ~FreeList() {}

    ITEM* findFirstFit(int size) {
        ITEM* current = head;
        while (current) {
            if (current->_size >= size) return current;
            current = current->next;
        }
        return nullptr;
    }

    void mergeAdjacentFreeBlocks() {
        if (!head) return;
        ITEM* current = head;
        while (current && current->next) {
            if (current->_addr + current->_size == current->next->_addr) {
                current->_size += current->next->_size;
                ITEM* temp = current->next;
                current->next = current->next->next;
                delete temp;
            } else {
                current = current->next;
            }
        }
        tail = current;
    }
};
