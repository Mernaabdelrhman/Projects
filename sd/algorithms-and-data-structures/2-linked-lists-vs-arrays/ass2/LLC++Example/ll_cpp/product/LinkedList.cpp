#include "LinkedList.h"
#include <iostream>

using namespace std;

LinkedList::LinkedList()
{
	head = NULL;
	tail = NULL;

}

int LinkedList::addFirst(int value)
{
	Item *it = new Item(value);
	if (head == NULL)
	{
		head = it;
		tail = it;
	}
	else
	{
		it->setNext(head);
		head = it;
	}
    
	return 0;
}

int LinkedList::addLast(int value)
{
	Item *newNode = new Item(value);
	if (!head)
	{
		head = newNode;
		tail = newNode; 
		return 0;
	}
	tail->setNext(newNode); 
	tail = newNode;	
		
	return 0;
}

int LinkedList::addAfter(Item *c_item, int value)
{
    if (c_item == nullptr)
        return -1; 

    Item *new_item = new Item(value);
    if (!new_item)
        return -1; 

    new_item->setNext(c_item->getNext());
    c_item->setNext(new_item);
    return 0; // Success
}


void LinkedList::showList()
{
	cout << "List elements are \n";

	for (Item *it = head; it != NULL; it = it->getNext())
	{
		cout << it->getValue() << endl;
	}
}

int LinkedList::getHeadValue()
{
	if (head == NULL)
		return 0;

	return head->getValue();
}

Item *LinkedList::getHead() const
{
	return head;
}

Item *LinkedList::getTail() const
{
	return tail;
}

int LinkedList::remFirst()
{
	if (!head)
	{
		return -1; 
	}

	Item *temp = head;
	head = head->getNext();
	delete temp;
	return 0;
}

int LinkedList::remLast()
{
	if (!head)
	{
		return -1; 
	}

	Item *current = head;
	Item *prev = nullptr;

	// Traverse the list until the last element
	while (current->getNext() != nullptr)
	{
		prev = current;
		current = current->getNext();
	}

	// If prev is nullptr, it means there's only one element in the list
	if (prev == nullptr)
	{
		delete head;
		head = nullptr;
		tail = nullptr; // Set tail to nullptr as well
	}
	else
	{
		delete prev->getNext();
		prev->setNext(nullptr);
		tail = prev; // Update tail to point to the new last node
	}

	return 0;
}
void LinkedList::remAfter(Item* c_item) {
    if (c_item == nullptr || c_item->getNext() == nullptr) {
        // Invalid input or the given item is the last node
        return;
    }

    // Save a pointer to the node that will be removed
    Item* temp = c_item->getNext();
    delete temp;
    // Update the next pointer of c_item to skip the next node
    c_item->setNext(temp->getNext());

    
}


int LinkedList::getSize() const {
    int count = 0;
    Item* current = head;
    while (current != nullptr) {
        count++;
        current = current->getNext();
    }
    return count;
}

bool LinkedList::isEmpty() const {
    return head == nullptr;
}

void LinkedList::clean() {
    while (head != nullptr) {
        remFirst();
    }
    delete head;
}


int LinkedList::getTailValue()
{
	if (tail == NULL)
		return 0;

	return tail->getValue();
}
