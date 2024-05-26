
#include "MemoryManager.h"
#include "MList.h"
#include "gtest/gtest.h"

class metaTest : public ::testing::Test {
 protected:
  virtual void SetUp() {
  }
 
  virtual void TearDown() {
    // Code here will be called immediately after each test
    // (right before the destructor).
  }
};

/* A simple example of Unit Test */
TEST_F(metaTest, testClaim) {
    MemoryManager* mm = new MemoryManager();
    mm->claimMemory(20); // Since you're not using the return value, you can directly call the function
    EXPECT_EQ(20, mm->getAllocList()->getHead()->_size);
    delete mm;
}

TEST_F(metaTest, testFree) {
    MemoryManager* mm = new MemoryManager();
    
    // Claim some memory first
    int addr = mm->claimMemory(20);
    // Free the claimed memory
    mm->freeMemory(addr);

    // Verify that the memory has been freed
    EXPECT_EQ(nullptr, mm->getAllocList()->findItem(addr)); // Check if the allocated block is removed
    EXPECT_EQ(addr, mm->getFreeList()->getHead()->_addr);
    EXPECT_EQ(100, mm->getFreeList()->getHead()->_size);

    delete mm;
}


