#include "MemoryManager.h"
#include <iostream>

MemoryManager::MemoryManager() {
    freeList.addItem(1000, 100); 
}

MemoryManager::~MemoryManager() {
   
}

int MemoryManager::claimMemory(int size) {
    MList::ITEM* freeBlock = freeList.findFirstFit(size);
    if (!freeBlock) return -1;

    int addr = freeBlock->_addr;
    if (freeBlock->_size > size) {
        
        freeBlock->_size -= size;
        freeBlock->_addr += size;
    } else {
        
        freeList.removeItem(freeBlock->_addr);
    }

    allocList.addItem(addr, size); 
    return addr; 
}

int MemoryManager::freeMemory(int addr) {
    std::cout << "Freeing memory at address: " << addr << std::endl;

    MList::ITEM* allocBlock = allocList.findItem(addr);
    if (!allocBlock) {
        std::cout << "No allocated block found at address: " << addr << std::endl;
        return -1; 
    }

    int size = allocBlock->_size;
    allocList.removeItem(addr); 
    freeList.addItem(addr, size); 

    std::cout << "Freed memory at address: " << addr << " with size: " << size << std::endl;
    freeList.mergeAdjacentFreeBlocks(); 
    return size; 
}


