#include "MList.h"
#include<iostream>
MList::MList() : head(nullptr), tail(nullptr) {}

MList::~MList() {
    cleanList();
}

void MList::addItem(int addr, int size) {
    ITEM* newItem = new ITEM(addr, size);

    if (!head) {
        head = newItem;
        return;
    }

    ITEM* current = head;
    ITEM* prev = nullptr;

    while (current && current->_addr < addr) {
        prev = current;
        current = current->next;
    }

    if (!prev) {
        newItem->next = head;
        head = newItem;
    } else {
        prev->next = newItem;
        newItem->next = current;
    }
}



void MList::removeItem(int addr) {
    ITEM* current = head;
    ITEM* prev = nullptr;
    while (current && current->_addr != addr) {
        prev = current;
        current = current->next;
    }
    if (!current) return;
    if (prev) {
        prev->next = current->next;
    } else {
        head = current->next;
    }
    if (!current->next) {
        tail = prev;
    }
    delete current;
}

MList::ITEM* MList::findItem(int addr) {
    ITEM* current = head;
    while (current) {
        if (current->_addr == addr) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}


void MList::mergeAdjacentFreeBlocks() {
    if (!head) return;
    
    ITEM* current = head;
    ITEM* prev = nullptr;

    while (current) {
        ITEM* nextNode = current->next;

        if (nextNode && current->_addr + current->_size == nextNode->_addr) {
            current->_size += nextNode->_size;
            current->next = nextNode->next;
            delete nextNode;
        } else {
            prev = current;
            current = nextNode;
        }
    }

    tail = prev;
}



void MList::cleanList() {
    while (head) {
        ITEM* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
}
