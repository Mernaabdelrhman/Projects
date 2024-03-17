#include "LinkedList.h"
#include <iostream>

using namespace std;

int LinkedList::addFirst(int value)
 {
		item *it = new item;
		it->value = value; 
		if(head == 0)
		{
			head = it;
			tail = it;
		}
		else
		{
			it->next = head;
			head = it;
		}
		return 0;
}
	
void LinkedList::showList()
{
	cout << "List elements are \n";
	
	for(item *it=head; it!=0; it=it->next)
	{
		cout << it->value << endl;
	}
}

int LinkedList::getHeadValue()
{
	return head->value;
}

int LinkedList::getTailValue()
{
	return tail->value;
}
