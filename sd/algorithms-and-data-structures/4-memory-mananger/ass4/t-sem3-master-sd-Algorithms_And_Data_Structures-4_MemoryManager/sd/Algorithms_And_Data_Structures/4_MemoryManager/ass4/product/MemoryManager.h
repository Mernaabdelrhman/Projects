#pragma once

#include "AllocList.h"
#include "FreeList.h"

class MemoryManager {
private:
    AllocList allocList;
    FreeList freeList;

public:
    MemoryManager();
    ~MemoryManager();

    int claimMemory(int size);
    int freeMemory(int addr);

    AllocList* getAllocList() { return &allocList; }
    FreeList* getFreeList() { return &freeList; }
};
