/**
 * @file singlelinkedlist.h
 * @author Humayun Kabir, Instructor, CSCI 161, VIU
 * @version 1.0.0
 * @date July 14, 2020
 *
 * SingleLinkedList class definition.
 *
 */


#ifndef __SINGLE_LINKED_LIST_HEADER__
#define __SINGLE_LINKED_LIST_HEADER__

class SingleLinkedList;
class SingleLinkedListTest;

/*
 * SingleLinkedListNode class definition
 * SingleLinkedListNode objects are being used to build a single linked list.
 */
class SingleLinkedListNode {

	friend class SingleLinkedList;	
	friend class SingleLinkedListTest;

	private:
		int _data;									//Data of the node
		SingleLinkedListNode* _next;				//Pointer to the next node
	
	public:
		SingleLinkedListNode(int data, SingleLinkedListNode* next):		//Constructor 
			_data(data), _next(next) {}

		~SingleLinkedListNode() {}					//Destructor
		
		const int getData() const { return _data;}
		
};


/*
 * SingleLinkedList class definition
 */
class SingleLinkedList {

	friend class SingleLinkedListTest;

	private:
		
		SingleLinkedListNode* _front; 	//Front of the list
		SingleLinkedListNode* _back;
		int _size; 		    	//Keeps track current size of the list			
		
		SingleLinkedListNode* previousNode(const int data);
		//Iterate through the list starting from list front.
		//Return the pointer of a node from the list whose next node has the data equal to 'data'.
		//Return NULL if the front node data is equal to 'data' or
		//no node in the list has data equal to 'data'.
		
		void deepCopy(const SingleLinkedList& other);
		//Deep copy all the nodes from the other linked list into this linked list.
		//All the nodes in this linked list must have newly allocated memory and 
		//appropriately linked.


	public:
		SingleLinkedList(); // Default Constructor
		//Create an empty list with its front pointing to NULL.


		~SingleLinkedList(); // Destructor
		//Remove all the nodes from the linked list and release memory from them.


		SingleLinkedList(const SingleLinkedList& other); //Copy Constructor
		//Copy all the nodes from the given linked list into a new linked list

		SingleLinkedList(SingleLinkedList&& temp);	//Move Constructor
		//Assign all the nodes of the temporary linked list to the new linked list

		SingleLinkedList& operator = (const SingleLinkedList& other); //Copy Assignment
		//Copy all the nodes from the right side linked list into left side linked list

		SingleLinkedList& operator = (SingleLinkedList&& temp);	//Move Assignment
		//Assign all the nodes from the temporary linked list to left side linked list.

		
		int size() const;
		//Return current size of the list.


		bool empty() const;
		//Return true if the list is empty, the list is empty if both _front and _back are assigned to
		//nullptr and _size is equal to zero.
		//Return false, otherwise

		
		void show() const;
		//Starting from the _front node print the data from all the nodes of the linked list separated by spaces.

		
		void pushFront(const int data);
		//Create a new single linked list node with the integer 'data'
		//Place the new node at the begining of this list'
		//Consider both empty and non-empty cases of the list to push the node at the front.
		//Increment the size of the list.


		void pushBack(const int data);
		//Create a new single linked list node with the integer 'data'
		//Locate the last node of this single linked list.
		//Place the new node after the last node of the list.
		//Consider both empty and non-empty cases of the list to push the node at the back.
		//Increment the size of the list.

		bool insertAfter(const int after, const int data);
		//Find the node in the 'list' which has data equal to 'after'.
		//If no such node is found, return false.
		//Otherwise, create a new node with the 'data', place the new node 
		//after the found node.
		//Consider the special cases of inserting after the back node.
		//Increment the size of the list and return true.  	


		bool insertBefore(const int before, const int data);
		//Find the node in the 'list' whose next node has data equal to 'before'.
		//If no such node is found, return false.
		//Otherwise, create a new node with the 'data', place the new node 
		//after the found node.
		//Consider the special cases of inserting before the front node.
		//Increment the size of the list and return true.  		
		
		
		
		SingleLinkedListNode* search(const int data) const;
		//Loop through this single linked list from the _front node to the _back node.
		//Campare the data of each node with 'data'.
		//If they are equal return the node.
		//If no such node is found return nullptr.
		
	
		const int front() const;
		//Return data from the front node of the list, if the list is not empty.
		//Return -1, if the list is empty.


		const int back() const;
		//Return data from the last node of the list, if the list is not empty.
		//Return -1, if the list is empty.


		void popFront();
		//Remove the first node from the linked list and release its memory. 
		//Consider empty, non-empty-single-node, and non-empty-multiple-node list while
		//popping from the front.
		//Decrement the size of the list if a node has been actually popped.


		void popBack();
		//Remove the last node from the linked list and release its memory. 
		//Consider empty, non-empty-single-node, and non-empty-multiple-node list while
		//popping from the back.
		//Decrement the size of the list if a node has been actually popped.
	
		
		bool remove(const int data);
		//Find the node with the 'data' from the linked list.
		//If no such node is found, do nothing, return false.
		//Otherwise, remove the node from the list and release its memory
		//and decrement the size of the list.
		//Consider following cases to remove the node from the list
		//	-empty list
		//	-node at the front
		//	-node at the back
		//	-node in the middle 
		
		void clear();
		//Remove all the nodes from the linked list until it is empty


		const int* array() const;
		//Dynamically allocate memory for an array of integers using list size as your arrray size.
		//Starting from the front of the list copy the data from all the nodes of the list into the
		//array and return the pointer of the array.


		bool equal(const SingleLinkedList& other) const;
		//Return true if 'other' linked list has same size
		//and each node in this list has matching
		//data of the corresponding node in 'other' list.
		//Return false, otherwise.


		void load(const char* fileName);
		//Open the file named 'filename' in read only mode.
		//Read the data from the file and push them at the end of the list.
		//Close the file after all data have been inserted.


		void save(const char* fileName);
		//Open the file named 'filename' in write only mode.
		//Write the data from the linked list into the file on a single line and separated by spaces.


};


#endif

