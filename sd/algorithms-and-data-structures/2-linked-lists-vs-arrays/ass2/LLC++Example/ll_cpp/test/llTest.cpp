#include "LinkedList.h"
#include "gtest/gtest.h"

class LinkedListTest : public ::testing::Test
{
protected:
    virtual void SetUp()
    {
    }

    virtual void TearDown()
    {
        // Code here will be called immediately after each test
        // (right before the destructor).
    }
};

TEST_F(LinkedListTest, addFirst)
{
    LinkedList list;
    EXPECT_EQ(0, list.addFirst(1));
    EXPECT_EQ(0, list.addFirst(2));
    EXPECT_EQ(2, list.getHeadValue());
    EXPECT_EQ(1, list.getTailValue());
    list.clean();
}

TEST_F(LinkedListTest, addLast)
{
    // Create a LinkedList instance
    LinkedList list;

    // Add some elements to the list
    list.addLast(1);
    list.addLast(2);
    list.addLast(3);
    // Test if the last element was added correctly
    EXPECT_EQ(3, list.getTailValue());
    list.clean();
}

TEST_F(LinkedListTest, addAfterNull)
{
    // Create a LinkedList instance
    LinkedList list;

    // Add some elements to the list
    list.addLast(1);
    list.addLast(2);
    list.addLast(3);

    // Attempt to add a new element after an unknown item (nullptr)
    // This should fail and return -1
    EXPECT_EQ(-1, list.addAfter(nullptr, 4));

    // Verify that the list remains unchanged
    EXPECT_EQ(3, list.getSize()); // The size of the list should remain unchanged

    // Verify that the list elements remain unchanged
    EXPECT_EQ(1, list.getHeadValue());
    EXPECT_EQ(3, list.getTailValue());

    // Clean up the list
    list.clean();
}
TEST_F(LinkedListTest, addAfter_ValidItem)
{
    // Create a LinkedList instance
    LinkedList list;

    // Add some elements to the list
    list.addLast(1);
    list.addLast(2);
    list.addLast(3);

    // Get a pointer to the second item in the list
    Item *secondItem = list.getHead()->getNext();

    // Attempt to add a new element after the second item
    EXPECT_EQ(0, list.addAfter(secondItem, 4));

    // Verify that the list has been updated correctly
    EXPECT_EQ(4, secondItem->getNext()->getValue()); // Check if the next item after the second item has the value 4
    EXPECT_EQ(4, list.getSize()); // The size of the list should have increased by 1

    // Clean up the list
    list.clean();
}




TEST_F(LinkedListTest, remFirst)
{
    // Create a LinkedList instance
    LinkedList list;

    // Add some elements to the list
    list.addLast(1);
    list.addLast(2);
    list.addLast(3);
    // Remove the first element
    list.remFirst();

    // Test if the first element was removed correctly
    EXPECT_EQ(2, list.getHeadValue()); // Assuming getHeadValue() returns the value of the head
    list.clean();
}

TEST_F(LinkedListTest, remLast)
{
    // Create a LinkedList instance
    LinkedList list;

    // Add some elements to the list
    list.addLast(1);
    list.addLast(2);
    list.addLast(3);

    // Remove the last element
    list.remLast();

    // Test if the last element was removed correctly
    EXPECT_EQ(2, list.getTailValue()); // Assuming getTailValue() returns the value of the tail
    list.clean();
}
TEST_F(LinkedListTest, remAfter)
{
    // Create a LinkedList instance
    LinkedList list;

    // Add some elements to the list
    list.addLast(1);
    list.addLast(2);
    list.addLast(3);

    // Get the second element in the list
    Item *firstItem = list.getHead();

    // Remove the element after the second element
    list.remAfter(firstItem);
    list.showList();
    // Verify that the next element after the second element is nullptr
    EXPECT_EQ(3, firstItem->getNext()->getValue());

    // Verify the size of the list after removal
    EXPECT_EQ(2, list.getSize());

    // Clean up the list
    list.clean();
}
TEST_F(LinkedListTest, remAfter_InvalidItem)
{
    // Create a LinkedList instance
    LinkedList list;

    // Add some elements to the list
    list.addLast(1);
    list.addLast(2);
    list.addLast(3);

    // Remove the element after a nullptr (invalid item)
    list.remAfter(nullptr);

    // Verify that the list remains unchanged
    EXPECT_EQ(3, list.getSize()); // The size of the list should remain unchanged

    // Verify that the list elements remain unchanged
    EXPECT_EQ(1, list.getHeadValue());
    EXPECT_EQ(3, list.getTailValue());

    // Clean up the list
    list.clean();
}


TEST_F(LinkedListTest, clean)
{
    // Create a LinkedList instance
    LinkedList list;

    // Add some elements to the list
    list.addLast(1);
    list.addLast(2);
    list.addLast(3);
        list.showList();

    // Clean the list
    list.clean();


    // Test if the list is empty after cleaning
    EXPECT_EQ(0, list.getSize()); // Assuming getSize() returns the number of elements in the list
    EXPECT_TRUE(list.isEmpty());  // Assuming isEmpty() returns true if the list is empty
}
