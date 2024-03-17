#include <string.h>
#include "linkedlist.h"
#include "unity.h"

#define MY_RUN_TEST(func) RUN_TEST(func, 0)

void setUp(void)
{
    // This is run before EACH test
}

void tearDown(void)
{
    // This is run after EACH test
}

void test_add_first_empty_list()
{
    ITEM *list = NULL;

    TEST_ASSERT_EQUAL(0, add_first(&list, 1));
    TEST_ASSERT_NOT_NULL(list);
    TEST_ASSERT_EQUAL(1, list->value);
    TEST_ASSERT_NULL(list->next);

   
}

void test_add_first_non_empty_list()
{
    ITEM *list = NULL;

    add_last(&list, 1);

    // Test adding first item to a non-empty list
    TEST_ASSERT_EQUAL(0, add_first(&list, 2));
    TEST_ASSERT_NOT_NULL(list);
    TEST_ASSERT_EQUAL(2, list->value);
    TEST_ASSERT_NOT_NULL(list->next);
    TEST_ASSERT_EQUAL(1, list->next->value);
    TEST_ASSERT_NULL(list->next->next);

   
}

void test_add_first_null_list()
{
    ITEM *list = NULL;

    // Test adding first item to a NULL list
    TEST_ASSERT_EQUAL(0, add_first(&list, 1));
    TEST_ASSERT_NOT_NULL(list);
    TEST_ASSERT_EQUAL(1, list->value);
    TEST_ASSERT_NULL(list->next);

}

void test_add_last_empty_list()
{
    ITEM *list = NULL;

    TEST_ASSERT_EQUAL(0, add_last(&list, 1));
    TEST_ASSERT_NOT_NULL(list);
    TEST_ASSERT_EQUAL(1, list->value);
    TEST_ASSERT_NULL(list->next);

}

void test_add_last_non_empty_list()
{
    ITEM *list = NULL;

    // Prepare list for testing
    add_last(&list, 1);

    // Test adding last item to a non-empty list
    TEST_ASSERT_EQUAL(0, add_last(&list, 2));
    TEST_ASSERT_NOT_NULL(list);
    TEST_ASSERT_EQUAL(1, list->value);
    TEST_ASSERT_NOT_NULL(list->next);
    TEST_ASSERT_EQUAL(2, list->next->value);
    TEST_ASSERT_NULL(list->next->next);

}

void test_add_after_valid_position()
{
    ITEM *list = NULL;

    // Prepare list for testing
    add_last(&list, 1);
    ITEM *c_item = list;

    // Test adding after a valid position
    TEST_ASSERT_EQUAL(0, add_after(list, c_item, 2));
    TEST_ASSERT_NOT_NULL(list);
    TEST_ASSERT_EQUAL(1, list->value);
    TEST_ASSERT_NOT_NULL(list->next);
    TEST_ASSERT_EQUAL(2, list->next->value);
    TEST_ASSERT_NULL(list->next->next);

   
}

void test_add_after_invalid_position()
{
    ITEM *list = NULL;

    // Prepare list for testing
    add_last(&list, 1);

    // Test adding after an invalid position
    TEST_ASSERT_EQUAL(-1, add_after(list, NULL, 2));

    // Clean up the list
    clean(&list);
}

void test_rem_first_valid()
{
    ITEM *list = NULL;

    // Prepare list for testing
    add_last(&list, 1);
    add_last(&list, 2);

    // Test removing first item from a valid list
    TEST_ASSERT_EQUAL(0, rem_first(&list));
    TEST_ASSERT_NOT_NULL(list);
    TEST_ASSERT_EQUAL(2, list->value);
    TEST_ASSERT_NULL(list->next);

    // Clean up the list
    clean(&list);
}

void test_rem_first_empty()
{
    ITEM *list = NULL;

    // Test removing first item from an empty list
    TEST_ASSERT_EQUAL(-1, rem_first(&list));
    TEST_ASSERT_NULL(list);
}

void test_rem_last_valid()
{
    ITEM *list = NULL;

    // Prepare list for testing
    add_last(&list, 1);
    add_last(&list, 2);

    // Test removing last item from a valid list
    TEST_ASSERT_EQUAL(0, rem_last(&list));
    TEST_ASSERT_NOT_NULL(list);
    TEST_ASSERT_EQUAL(1, list->value);
    TEST_ASSERT_NULL(list->next);

 
}

void test_rem_last_empty()
{
    ITEM *list = NULL;

    // Test removing last item from an empty list
    TEST_ASSERT_EQUAL(-1, rem_last(&list));
    TEST_ASSERT_NULL(list);
}

void test_rem_after_valid()
{
    ITEM *list = NULL;

    // Prepare list for testing
    add_last(&list, 1);
    add_last(&list, 2);
    ITEM *c_item = list;

    // Test removing after a valid position
    TEST_ASSERT_EQUAL(0, rem_after(list, c_item));
    TEST_ASSERT_NOT_NULL(list);
    TEST_ASSERT_EQUAL(1, list->value);
    TEST_ASSERT_NULL(list->next);

}


void test_rem_after_invalid()
{
    ITEM *list = NULL;

    // Prepare list for testing
    add_last(&list, 1);

    // Test removing after an invalid position
    TEST_ASSERT_EQUAL(-1, rem_after(list, NULL));

}

int main (int argc, char * argv[])
{
    UnityBegin();

    /* Put your UTs here */
    MY_RUN_TEST(test_add_first_empty_list);
    MY_RUN_TEST(test_add_first_non_empty_list);
    MY_RUN_TEST(test_add_last_empty_list);
    MY_RUN_TEST(test_add_last_non_empty_list);
    MY_RUN_TEST(test_add_after_valid_position);
    MY_RUN_TEST(test_add_after_invalid_position);
    MY_RUN_TEST(test_rem_first_valid);
    MY_RUN_TEST(test_rem_first_empty);
    MY_RUN_TEST(test_rem_last_valid);
    MY_RUN_TEST(test_rem_last_empty);
    MY_RUN_TEST(test_rem_after_valid);
    MY_RUN_TEST(test_rem_after_invalid);
    MY_RUN_TEST(test_add_first_null_list);

    return UnityEnd();
}
