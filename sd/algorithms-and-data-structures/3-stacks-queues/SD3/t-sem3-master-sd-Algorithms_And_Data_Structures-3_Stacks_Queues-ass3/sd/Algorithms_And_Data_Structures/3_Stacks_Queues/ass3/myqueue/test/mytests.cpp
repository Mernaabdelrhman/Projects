#include "MyStack.h"
#include "MyQueue.h"
#include "gtest/gtest.h"

class metaTest : public ::testing::Test
{
protected:
  virtual void SetUp()
  {
    queue = new MyQueue(sizeof(int)); 
  }

  virtual void TearDown()
  {
    delete queue;
  }

  MyQueue *queue;
};

// Test enqueue operation
TEST_F(metaTest, EnqueueTest)
{
    int value1 = 4;
    int value2 = 2;
    int value3 = 42;

    // Enqueue the value
    EXPECT_EQ(0, queue->myQueueEnqueue(&value1));
    EXPECT_EQ(0, queue->myQueueEnqueue(&value2));
    EXPECT_EQ(0, queue->myQueueEnqueue(&value3));
    

    // Optionally, perform other assertions related to queue state or behavior
}


// Test dequeue operation
TEST_F(metaTest, DequeueTest) {
    int value = 42;

    EXPECT_EQ(0, queue->myQueueEnqueue(&value));

    int dequeuedValue;
    EXPECT_EQ(0, queue->myQueueDequeue(&dequeuedValue));

    // Check if the dequeued value matches the original value
    EXPECT_EQ(value, dequeuedValue);
}

int main(int argc, char **argv)
{
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
