#include "MyStack.h"
#include <cstdlib>
#include <cstring>
/* The stack is an abstract data type.
 * this means that the internal structures are
 * never exposed to the users of the library.
 */

/* Note: the stacks have no knowledge of what types
 * they are storing. This is not a concern of the stack
 */

MyStack::MyStack(std::size_t objsize) : itemSize(objsize), numElem(0), top(nullptr)
{
}

bool MyStack::IsEmpty()
{
	if (top == nullptr)
	{
		return true;
	}
	else
	{
		return false;
	}
}
int MyStack::myStackPush(void *obj)
{
	if(obj == nullptr)
	{
		return -1;
	}
	Node *newNode = new Node();
	newNode->data = new char[itemSize];
	memcpy(newNode->data, obj, itemSize);
	numElem++;
	if (IsEmpty())
	{
		newNode->next = nullptr;
		top = newNode;
	}
	else
	{
		newNode->next = top;
		top = newNode;
	}
	
	return 0;
}

int MyStack::myStackPop(void *obj)
{
	if (IsEmpty())
		return -1; // Stack underflow

	Node *delptr = top;
	top = top->next;							// Move top to the next node
	memcpy(obj, delptr->data, itemSize);		// Copy data from node to obj
	delete[] static_cast<char *>(delptr->data); // Deallocate data memory
	delete delptr;								// Deallocate node
	--numElem;									// Decrement element count

	return 0; // Success
}

MyStack::~MyStack()
{
	while (top != nullptr)
	{
		Node *temp = top;
		top = top->next;
		delete[] static_cast<char *>(temp->data); 
		delete temp;							  // Deallocate the node
	}
}

std::size_t MyStack::myStackNoOfElem()
{
	return numElem;
}
