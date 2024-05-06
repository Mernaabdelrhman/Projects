#include "gtest/gtest.h"
#include "MyStack.h"

// Test fixture for MyStack tests
class MyStackTest : public ::testing::Test
{
protected:
  void SetUp() override
  {
    stack = new MyStack(sizeof(int)); 
    Charstack = new MyStack(sizeof(int)); 

  }

  void TearDown() override
  {
    delete stack;
    delete Charstack; 
  }

  MyStack *stack;
  MyStack *Charstack;
};

TEST_F(MyStackTest, PushAndPop)
{
  //int value = 42;
  EXPECT_EQ(-1, stack->myStackPush(nullptr));
  EXPECT_EQ(0, stack->myStackNoOfElem());

  int poppedValue;
  EXPECT_EQ(-1, stack->myStackPop(&poppedValue));
 // EXPECT_EQ(value, poppedValue);
  EXPECT_EQ(0, stack->myStackNoOfElem());
}
TEST_F(MyStackTest, PushAndPop)
{
  int value = 42;
  EXPECT_EQ(0, stack->myStackPush(&value));
  EXPECT_EQ(0, stack->myStackNoOfElem());

  int poppedValue;
  EXPECT_EQ(-1, stack->myStackPop(&poppedValue));
  EXPECT_EQ(value, poppedValue);
  EXPECT_EQ(0, stack->myStackNoOfElem());
}

TEST_F(MyStackTest, PushAndPopChar)
{
  char value = 42;
  EXPECT_EQ(0, Charstack->myStackPush(&value));
  EXPECT_EQ(1, Charstack->myStackNoOfElem());

  char poppedValue;
  EXPECT_EQ(0, Charstack->myStackPop(&poppedValue));
  EXPECT_EQ(value, poppedValue);
  EXPECT_EQ(0, Charstack->myStackNoOfElem());
}

// Test stack underflow
TEST_F(MyStackTest, StackUnderflow)
{
  int value;
  EXPECT_EQ(-1, stack->myStackPop(&value));
}


int main(int argc, char **argv)
{
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
