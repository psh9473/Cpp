/**
 * @file singlelinkedlisttest.cpp
 * @author Humayun Kabir, Instructor, CSCI 161, VIU
 * @version 1.0.1
 * @date March 10. 2024
 *
 * Performs unit tests on the functions of SingleLinkedList class.
 *
 */


#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE assignment3_single_linked_list

#include <boost/test/unit_test.hpp>

#include <iostream>
#include <fstream>
#include <assert.h>
#include "singlelinkedlist.h"
#include "singlelinkedlisttest.h"

using namespace std;

bool isEqualArray(const int* array1, const int size1, const int* array2, const int size2);
bool isArrayInFile(const int* array, const int size, const char* file);

bool SingleLinkedListTest::isArrayInList(const int* array, const int size, const SingleLinkedList& list){
	if(list._front == nullptr || list._back == nullptr || size != list._size) {
		return false;
	}
	int count = 0;
	SingleLinkedListNode* node = list._front;
	while(node != nullptr) {
		if(count >= size || node->_data != array[count]) {
			return false;
		}
		++count;
		node = node->_next;
	}

	if( node != nullptr || count < list._size) {
		return false;
	}
	return true;
}


void SingleLinkedListTest::clearTestList(SingleLinkedList& list) {
    if(list._front == nullptr || list._back == nullptr || list._size ==0) {
        return;
    }
    SingleLinkedListNode* node = list._front;
    SingleLinkedListNode* next = node->_next;
    delete node;
    while( next != nullptr) {
        node = next;
        next = next->_next;
        delete node;
    }
    list._front = list._back = nullptr;
    list._size = 0;

}



void SingleLinkedListTest::putArrayIntoTestList(const int* array, const int size, SingleLinkedList& list) {
    
    for (int i = 0; i < size; i++) {
        SingleLinkedListNode* node = new SingleLinkedListNode(array[i], nullptr);
        if(list._front == nullptr && list._back == nullptr) {
            list._front = list._back = node;
        }
        else {
            list._back->_next = node;
            list._back = node;
        }
        list._size++;
    }
}


SingleLinkedList SingleLinkedListTest::createSingleNodeList() {
	SingleLinkedList list;
	SingleLinkedListNode* node2 = new SingleLinkedListNode(20, nullptr);
	SingleLinkedListNode* node1 = new SingleLinkedListNode(10, node2);
	list._front = node1;
	list._back = node2;
	list._size = 2;
	return list;
}	


bool SingleLinkedListTest::testDefaultConstructor() {
	SingleLinkedList list;
	if(list._front != nullptr || list._back != nullptr || list._size != 0 ) {
		cout<<"reason: _front, or _back, or _size or all are not correct"<<endl;
		return false;
	}
	return true;
}


bool SingleLinkedListTest::testSize() {
	SingleLinkedList list;
	if(list.size() != 0) {
		cout<<"reason: size is not zero for the empty list"<<endl;
		return false;
	}
	int size = 5;
	int array[size] = {10, 20, 30, 40, 50};
	putArrayIntoTestList(array, size, list);
	if(list.size() != size) {
		cout<<"reason: size is not correct for the multi node list"<<endl;
		return false;
	}
	return true;
}


bool SingleLinkedListTest::testEmpty(){
	SingleLinkedList list;
	if(list.empty() != true) {
		cout<<"reason: empty is not true for the empty list"<<endl;
		return false;
	}
	int size = 5;
	int array[size] = {10, 20, 30, 40, 50};
	putArrayIntoTestList(array, size, list);
	if(list.empty() != false) {
		cout<<"reason: empty is not false for a non-empty list"<<endl;
		return false;
	}
	return true;
}


bool SingleLinkedListTest::testShow() {
	SingleLinkedList list;
	cout<<"show() empty list"<<endl;
	list.show();
	int size = 5;
	int array[size] = {10, 20, 30, 40, 50};
	putArrayIntoTestList(array, size, list);
	cout<<"show() non-empty list"<<endl;
	list.show();
	return true;
}


bool SingleLinkedListTest::testSearch() {
	SingleLinkedList list;
	int testArray1[5] = {10, 20, 30, 40, 50};
	if (list.search(10) != nullptr) {
		cout<<"reason: does not return nullptr when searched in the empty list"<<endl;
		return false;
	}
	putArrayIntoTestList(testArray1, 5, list);
	if (list.search(60) != nullptr) {
		cout<<"reason: does not return nullptr when searched a non-existing node in the list"<<endl;
		return false;
	}
	if (list.search(testArray1[0]) == nullptr ||
		list.search(testArray1[0])->_data != testArray1[0] ||
		list.search(testArray1[2]) == nullptr ||
		list.search(testArray1[2])->_data != testArray1[2] ||
		list.search(testArray1[4]) == nullptr ||
		list.search(testArray1[4])->_data != testArray1[4] ) {
			cout<<"reason: returns nullptr or incorrect node when searched an existing node in the list"<<endl;
		return false;
		}
	
	clearTestList(list);
	return true;
}


bool SingleLinkedListTest::testPreviousNode() {
    SingleLinkedList list;
	if(list.previousNode(10) != nullptr) {
		cout<<"reason: does not return nullptr when called on an empty list"<<endl;
		return false;
	}

    SingleLinkedListNode* nodeFifty = new SingleLinkedListNode(50, 0);
    list._front = list._back = nodeFifty;
     ++list._size;
    SingleLinkedListNode* nodeFourty = new SingleLinkedListNode(40, list._front);
    list._front = nodeFourty;
     ++list._size;
    SingleLinkedListNode* nodeThirty = new SingleLinkedListNode(30, list._front);
    list._front = nodeThirty;
     ++list._size;
    SingleLinkedListNode* nodeTweenty = new SingleLinkedListNode(20, list._front);
    list._front = nodeTweenty;
     ++list._size;
    SingleLinkedListNode* nodeTen = new SingleLinkedListNode(10, list._front);
    list._front = nodeTen;
     ++list._size;

    if (list.previousNode(10) != nullptr ) {
		cout<<"reason: does not return nullptr when called to get the prevous node of the front node of the list"<<endl;
		return false;
	}

    SingleLinkedListNode* prevTweenty = list.previousNode(20);
    SingleLinkedListNode* prevThirty = list.previousNode(30);
    SingleLinkedListNode* prevFourty = list.previousNode(40);
    SingleLinkedListNode* prevFifty = list.previousNode(50);

    if ( prevTweenty != nodeTen ||
		prevTweenty->_data != 10 ||
        prevThirty != nodeTweenty ||
		prevThirty->_data != 20 ||
        prevFourty != nodeThirty ||
		prevFourty->_data != 30 ||
		prevFifty != nodeFourty ||
		prevFifty->_data != 40 ) {
			cout<<"reason: does not return non-nullptr when called to get the prevous node of the non-front node of the list"<<endl;
			return false;
		}
	clearTestList(list);
	return true;
}


bool SingleLinkedListTest::testPushFront() {
	SingleLinkedList list;
	list.pushFront(10);
	if (list._front == nullptr || 
		list._front->_data != 10 ||
		list._front != list._back ||
		list._front->_next != nullptr ||
		list._back == nullptr ||
		list._back->_data != 10 ||
		list._back->_next != nullptr ||
		list._size != 1 ) {
			cout<<"reason: pointers or data or both are not correct after pushing first time at the front"<<endl;
			return false;
		}

	list.pushFront(20);
	if (list._front == nullptr || 
		list._front->_data != 20 ||
		list._front->_next == nullptr ||
		list._front->_next->_data != 10 ||
		list._front->_next != list._back ||
		list._front->_next->_next != nullptr ||
		list._back == nullptr || 
		list._back->_data != 10 ||
		list._back->_next != nullptr ||
		list._size != 2 ) {
			cout<<"reason: pointers or data or both are not correct after pushing second time at the front"<<endl;
			return false;
		}

	list.pushFront(30);
	if (list._front == nullptr || 
		list._front->_data != 30 ||
		list._front->_next == nullptr ||
		list._front->_next->_data != 20 ||
		list._front->_next->_next == nullptr ||
		list._front->_next->_next->_data != 10 ||
		list._front->_next->_next != list._back ||
		list._front->_next->_next->_next != nullptr ||
		list._back == nullptr ||
		list._back->_data != 10 ||
		list._back->_next != nullptr ||
		list._size != 3 ) {
			cout<<"reason: pointers or data or both are not correct after pushing third time at the front"<<endl;
			return false;
		}
	clearTestList(list);
	return true;

}


bool SingleLinkedListTest::testPushBack() {
	SingleLinkedList list;
	list.pushBack(10);
	if (list._front == nullptr || 
		list._front->_data != 10 ||
		list._front != list._back ||
		list._front->_next != nullptr ||
		list._back == nullptr ||
		list._back->_data != 10 ||
		list._back->_next != nullptr ||
		list._size != 1 ) {
			cout<<"reason: pointers or data or both are not correct after pushing first time at the back"<<endl;
			return false;
		}

	list.pushBack(20);
	if (list._front == nullptr || 
		list._front->_data != 10 ||
		list._front->_next == nullptr ||
		list._front->_next->_data != 20 ||
		list._front->_next != list._back ||
		list._front->_next->_next != nullptr ||
		list._back == nullptr || 
		list._back->_data != 20 ||
		list._back->_next != nullptr ||
		list._size != 2 ) {
			cout<<"reason: pointers or data or both are not correct after pushing second time at the back"<<endl;
			return false;
		}

	list.pushBack(30);
	if (list._front == nullptr || 
		list._front->_data != 10 ||
		list._front->_next == nullptr ||
		list._front->_next->_data != 20 ||
		list._front->_next->_next == nullptr ||
		list._front->_next->_next->_data != 30 ||
		list._front->_next->_next != list._back ||
		list._front->_next->_next->_next != nullptr ||
		list._back == nullptr ||
		list._back->_data != 30 ||
		list._back->_next != nullptr ||
		list._size != 3 ) {
			cout<<"reason: pointers or data or both are not correct after pushing third time at the back"<<endl;
			return false;
		}

	clearTestList(list);
	return true;
}

bool SingleLinkedListTest::testInsertAfter() {
	SingleLinkedList list;
	if (list._size != 0 ||
		list.insertAfter(10, 20) != false ||
		list._size != 0 ||
		list._front != nullptr ||
		list._back != nullptr ) {
			cout<<"reason: list is not empty after inserting after in an empty list"<<endl;
			return false;
		}
	
	int testArray1[3] = {10, 20, 40};
	putArrayIntoTestList(testArray1, 3, list);
	if (list.insertAfter(40, 50) != true ||
		list._size != 4 ||
		list._front == nullptr ||
		list._front->_data != 10 ||
		list._front->_next == nullptr ||
		list._front->_next->_data != 20 ||
		list._front->_next->_next == nullptr ||
		list._front->_next->_next->_data != 40 ||
		list._front->_next->_next->_next == nullptr ||
		list._front->_next->_next->_next->_data != 50 ||
		list._front->_next->_next->_next != list._back ||
		list._front->_next->_next->_next->_next != nullptr ||
		list._back->_data != 50 ||
		list._back->_next != nullptr ) {
			cout<<"reason: list node pointers or data or both are not correct after inserting after the back node"<<endl;
			return false;
		}

		if (list.insertAfter(60, 30) != false ||
		list._size != 4 ||
		list._front == nullptr ||
		list._front->_data != 10 ||
		list._front->_next == nullptr ||
		list._front->_next->_data != 20 ||
		list._front->_next->_next == nullptr ||
		list._front->_next->_next->_data != 40 ||
		list._front->_next->_next->_next == nullptr ||
		list._front->_next->_next->_next->_data != 50 ||
		list._front->_next->_next->_next != list._back ||
		list._front->_next->_next->_next->_next != nullptr ||
		list._back->_data != 50 ||
		list._back->_next != nullptr ) {
			cout<<"reason: list node pointers or data or both are not correct after inserting after a non-existing node"<<endl;
			return false;
		}

		if (list.insertAfter(20, 30) != true ||
		list._size != 5 ||
		list._front == nullptr ||
		list._front->_data != 10 ||
		list._front->_next == nullptr ||
		list._front->_next->_data != 20 ||
		list._front->_next->_next == nullptr ||
		list._front->_next->_next->_data != 30 ||
		list._front->_next->_next->_next == nullptr ||
		list._front->_next->_next->_next->_data != 40 ||
		list._front->_next->_next->_next->_next == nullptr ||
		list._front->_next->_next->_next->_next->_data != 50 ||
		list._front->_next->_next->_next->_next != list._back ||
		list._front->_next->_next->_next->_next->_next != nullptr ||
		list._back->_data != 50 ||
		list._back->_next != nullptr ) {
			cout<<"reason: list node pointers or data or both are not correct after inserting after an existing node"<<endl;
			return false;
		}
	clearTestList(list);

	return true;
}

bool SingleLinkedListTest::testInsertBefore() {
	SingleLinkedList list;
	
	if (list._size != 0 ||
		list.insertBefore(10, 20) != false ||
		list._size != 0 ||
		list._front != nullptr ||
		list._back != nullptr ) {
			cout<<"reason: list is not empty after inserting in an empty list"<<endl;
			return false;
		}
	
	int testArray1[3] = {20, 40, 50};
	putArrayIntoTestList(testArray1, 3, list);
	if (list.insertBefore(20, 10) != true ||
		list._size != 4 ||
		list._front == nullptr ||
		list._front->_data != 10 ||
		list._front->_next == nullptr ||
		list._front->_next->_data != 20 ||
		list._front->_next->_next == nullptr ||
		list._front->_next->_next->_data != 40 ||
		list._front->_next->_next->_next == nullptr ||
		list._front->_next->_next->_next->_data != 50 ||
		list._front->_next->_next->_next != list._back ||
		list._front->_next->_next->_next->_next != nullptr ||
		list._back->_data != 50 ||
		list._back->_next != nullptr ) {
			cout<<"reason: list node pointers or data or both are not correct after inserting before the front node list"<<endl;
			return false;
		}

	if (list.insertBefore(60, 30) != false ||
		list._size != 4 ||
		list._front == nullptr ||
		list._front->_data != 10 ||
		list._front->_next == nullptr ||
		list._front->_next->_data != 20 ||
		list._front->_next->_next == nullptr ||
		list._front->_next->_next->_data != 40 ||
		list._front->_next->_next->_next == nullptr ||
		list._front->_next->_next->_next->_data != 50 ||
		list._front->_next->_next->_next != list._back ||
		list._front->_next->_next->_next->_next != nullptr ||
		list._back->_data != 50 ||
		list._back->_next != nullptr ) {
			cout<<"reason: list node pointers or data or both are not correct after inserting before a non-existing node of the list"<<endl;
			return false;
		}
	

	if (list.insertBefore(40, 30) != true ||
		list._size != 5 ||
		list._front == nullptr ||
		list._front->_data != 10 ||
		list._front->_next == nullptr ||
		list._front->_next->_data != 20 ||
		list._front->_next->_next == nullptr ||
		list._front->_next->_next->_data != 30 ||
		list._front->_next->_next->_next == nullptr ||
		list._front->_next->_next->_next->_data != 40 ||
		list._front->_next->_next->_next->_next == nullptr ||
		list._front->_next->_next->_next->_next->_data != 50 ||
		list._front->_next->_next->_next->_next != list._back ||
		list._front->_next->_next->_next->_next->_next != nullptr ||
		list._back->_data != 50 ||
		list._back->_next != nullptr ) {
			cout<<"reason: list node pointers or data or both are not correct after inserting before an existing node of the list"<<endl;
			return false;
		}
	clearTestList(list);
	return true;
}


bool SingleLinkedListTest::testPopFront() {
	SingleLinkedList list;
	list.popFront();
	if (list._size != 0 ||
		list._front != nullptr ||
		list._back != nullptr) {
			cout<<"reason: list is not empty after popping from the front of an empty list"<<endl;
			return false;
		}
	
	int array1[1] ={10};
	putArrayIntoTestList(array1, 1, list);
	list.popFront();
	if (list._size != 0 ||
		list._front != nullptr ||
		list._back != nullptr ) {
			cout<<"reason: list is not empty after popping from the front of a single node list"<<endl;
			return false;
		}

	clearTestList(list);
	int array2[4] = {10, 20, 40, 50};
	putArrayIntoTestList(array2, 4, list);
	list.popFront();
	if (list._size != 3 ||
		list._front == nullptr ||
		list._front->_data != 20 ||
		list._front->_next == nullptr ||
		list._front->_next->_data != 40 ||
		list._front->_next->_next == nullptr ||
		list._front->_next->_next->_data != 50 ||
		list._front->_next->_next != list._back ||
		list._front->_next->_next->_next != nullptr ||
		list._back->_data != 50 ||
		list._back->_next != nullptr ) {
			cout<<"reason: list node pointers or data or both are not correct after popping from the front of a multi node list"<<endl;
			return false;
		}

	clearTestList(list);
	return true;
}


bool SingleLinkedListTest::testPopBack() {
	SingleLinkedList list;
	list.popBack();
	if (list._size != 0 ||
		list._front != nullptr ||
		list._back != nullptr) {
			cout<<"reason: list is not empty after popping from the back of an empty list"<<endl;
			return false;
		}

	int array1[1] ={10};
	putArrayIntoTestList(array1, 1, list);
	list.popBack();
	if (list._size != 0 ||
		list._front != nullptr ||
		list._back != nullptr ) {
			cout<<"reason: list is not empty after popping from the back of a single node list"<<endl;
			return false;
		}

	clearTestList(list);
	int array2[4] = {10, 20, 40, 50};
	putArrayIntoTestList(array2, 4, list);
	list.popBack();
	if (list._size != 3 ||
		list._front == nullptr ||
		list._front->_data != 10 ||
		list._front->_next == nullptr ||
		list._front->_next->_data != 20 ||
		list._front->_next->_next == nullptr ||
		list._front->_next->_next->_data != 40 ||
		list._front->_next->_next != list._back ||
		list._front->_next->_next->_next != nullptr ||
		list._back->_data != 40 ||
		list._back->_next != nullptr ) {
			cout<<"reason: list node pointers or data or both are not correct after popping from the back of a multi node list"<<endl;
			return false;
		}

	clearTestList(list);
	return true;
	
}


bool SingleLinkedListTest::testRemove() {
	SingleLinkedList list;
	if (list.remove(10) != false ||
		list._size != 0 ||
		list._front != nullptr ||
		list._back != nullptr ) {
			cout<<"reason: list is not empty after removing from an empty list"<<endl;
			return false;
		}

	int array1[1] ={10};
	putArrayIntoTestList(array1, 1, list);
	if (list._size != 1 ||
		list.remove(10) != true ||
		list._size != 0 ||
		list._front != nullptr ||
		list._back != nullptr ) {
			cout<<"reason: list is not empty after removing from a single node list"<<endl;
			return false;
		}

	clearTestList(list);
	int array2[4] = {10, 20, 40, 50};
	putArrayIntoTestList(array2, 4, list);
	
	if (list.remove(array2[0]) != true ||
		list._size != 3 ||
		list._front == nullptr ||
		list._front->_data != 20 ||
		list._front->_next == nullptr ||
		list._front->_next->_data != 40 ||
		list._front->_next->_next == nullptr ||
		list._front->_next->_next->_data != 50 ||
		list._front->_next->_next != list._back ||
		list._front->_next->_next->_next != nullptr ||
		list._back->_data != 50 ||
		list._back->_next != nullptr ) {
			cout<<"reason: list node pointers or data or both are not correct after removing the front node from a non-empty list"<<endl;
			return false;
		}


	clearTestList(list);
	putArrayIntoTestList(array2, 4, list);
	if (list.remove(array2[3]) != true ||
		list._size != 3 ||
		list._front == nullptr ||
		list._front->_data != 10 ||
		list._front->_next == nullptr ||
		list._front->_next->_data != 20 ||
		list._front->_next->_next == nullptr ||
		list._front->_next->_next->_data != 40 ||
		list._front->_next->_next != list._back ||
		list._front->_next->_next->_next != nullptr ||
		list._back->_data != 40 ||
		list._back->_next != nullptr ) {
			cout<<"reason: list node pointers or data or both are not correct after removing the back node from a non-empty list"<<endl;
			return false;
		}
	
	clearTestList(list);
	putArrayIntoTestList(array2, 4, list);
	if (list.remove(array2[1]) != true ||
		list._size != 3 ||
		list._front == nullptr ||
		list._front->_data != 10 ||
		list._front->_next == nullptr ||
		list._front->_next->_data != 40 ||
		list._front->_next->_next == nullptr ||
		list._front->_next->_next->_data != 50 ||
		list._front->_next->_next != list._back ||
		list._front->_next->_next->_next != nullptr ||
		list._back->_data != 50 ||
		list._back->_next != nullptr ) {
			cout<<"reason: list node pointers or data or both are not correct after removing a middle node from a non-empty list"<<endl;
			return false;
		}

	clearTestList(list);
	putArrayIntoTestList(array2, 4, list);
	if (list.remove(30) != false ||
		list._size != 4 ||
		list._front == nullptr ||
		list._front->_data != 10 ||
		list._front->_next == nullptr ||
		list._front->_next->_data != 20 ||
		list._front->_next->_next == nullptr ||
		list._front->_next->_next->_data != 40 ||
		list._front->_next->_next->_next == nullptr ||
		list._front->_next->_next->_next->_data != 50 ||
		list._front->_next->_next->_next != list._back ||
		list._front->_next->_next->_next->_next != nullptr ||
		list._back->_data != 50 ||
		list._back->_next != nullptr ) {
			cout<<"reason: list node pointers or data or both are not correct after removing a non-existing node from a non-empty list"<<endl;
			return false;
		}
	
	clearTestList(list);
	return true;
}

bool SingleLinkedListTest::testFront() {
	SingleLinkedList list;
	if(list.front() != -1) {
		cout<<"reason: does not return -1 from an empty list"<<endl;
		return false;
	}
	int size = 5;
	int array[size] = {10, 20, 30, 40, 50};
	putArrayIntoTestList(array, size, list);
	if(list.front() != array[0]) {
		cout<<"reason: does not return the data from the front node"<<endl;
		return false;
	}
	clearTestList(list);
	return true;
}


bool SingleLinkedListTest::testBack() {
	SingleLinkedList list;
	if(list.back() != -1) {
		cout<<"reason: does not return -1 from an empty list"<<endl;
		return false;
	}
	int size = 5;
	int array[size] = {10, 20, 30, 40, 50};
	putArrayIntoTestList(array, size, list);
	if(list.back() != array[size-1]) {
		cout<<"reason: does not return the data from the back node from a multi node list"<<endl;
		return false;
	}
	clearTestList(list);
	return true;
}


bool SingleLinkedListTest::testClear() {
	SingleLinkedList list;
	int size = 5;
	int array[size] = {10, 20, 30, 40, 50};
	putArrayIntoTestList(array, size, list);
	list.clear();
	if(list._front != nullptr || list._back != nullptr || list._size != 0) {
		cout<<"reason: list is not empty after clearing a non-empty list"<<endl;
		return false;
	}
	clearTestList(list);
	return true;
}


bool SingleLinkedListTest::testArray() {
	const int arraySize = 5;
	const int array[arraySize] ={10, 20, 30, 40, 50};
	SingleLinkedList list;
	const int* listArray = nullptr;
	listArray = list.array();
	if (listArray != nullptr ) {
		delete [] listArray;
		cout<<"reason: does not return nullptr when called on an empty list"<<endl;
		return false;
	}

	listArray = nullptr;
	putArrayIntoTestList(array, arraySize, list);
	listArray = list.array();
	if(listArray == nullptr ||
		isEqualArray(listArray, list._size, array, arraySize) != true ) {
			cout<<"reason: returns nullptr or an array pointer with wrong elements in it"<<endl;
			return false;
	}
	delete [] listArray;
	clearTestList(list);
	return true;
}


bool SingleLinkedListTest::testEqual() {
	SingleLinkedList list1;
	SingleLinkedList list2;
	if(list1.equal(list2) != true) {
		cout<<"reason: two empty lists are not equal"<<endl;
		return false;
	}

	int size1 = 5;
	int array1[size1] = {10, 20, 30, 40, 50};
	putArrayIntoTestList(array1, size1, list1);
	putArrayIntoTestList(array1, size1, list2);

	if(list1.equal(list2) != true) {
		cout<<"reason: two equal lists are not equal"<<endl;
		return false;
	}

	clearTestList(list2);

	int size2 = 10;
	int array2[size2] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 20};
	putArrayIntoTestList(array2, size2, list2);
	if(list1.equal(list2) != false) {
		cout<<"reason: two different size lists are equal"<<endl;
		return false;
	}
	clearTestList(list2);

	int size3 = 5;
	int array3[size3] = {50, 40, 30, 20, 10};
	putArrayIntoTestList(array3, size3, list2);

	if(list1.equal(list2) != false) {
		cout<<"reason: two different element order lists are equal"<<endl;
		return false;
	}
	clearTestList(list2);

	int array4[5] = {100, 200, 300, 400, 500};
	putArrayIntoTestList(array4, 5, list2);
	if(list1.equal(list2) != false) {
		cout<<"reason: two different element lists are equal"<<endl;
		return false;
	}
	clearTestList(list1);
	clearTestList(list2);
	return true;
}


bool SingleLinkedListTest::testLoad() {
	SingleLinkedList list;
	const int size = 28;
	const int array[size] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 30, 40, 50, 55, 60, 70, 80, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99};
	list.load("resource/listinput.txt");
	if( list._front == nullptr ||
		list._back == nullptr ||
		list._size != size ||
		isArrayInList(array, size, list) != true) {
			cout<<"reason: loaded node values are not correct"<<endl;
			return false;
	}
	clearTestList(list);
	return true;
}


bool SingleLinkedListTest::testSave() {
	SingleLinkedList list;
	int size = 5;
	int array[size] = {10, 20, 30, 40, 50};
	putArrayIntoTestList(array, size, list);
	list.save("test/resource/singlelisttestoutput.txt");
	if(isArrayInFile(array, size, "test/resource/singlelisttestoutput.txt") != true) {
		cout<<"reason: saved node values are not correct"<<endl;
		return false;
	}
	clearTestList(list);
	return true;
}


bool SingleLinkedListTest::isDeepCopy(SingleLinkedList& list1, SingleLinkedList& list2) {
	if(list1._front == list2._front || list1._back == list2._back || list1._size != list2._size) {
		return false;
	}

	SingleLinkedListNode* iterator1 = list1._front;
	SingleLinkedListNode* iterator2 = list2._front;
	while(iterator1) {
		if(	iterator2 == nullptr || 
			iterator1 == iterator2 ||
			iterator1->_data != iterator2->_data) {
			return false;
		}
		iterator1 = iterator1->_next;
		iterator2 = iterator2->_next;
	}

	return true;

}


bool SingleLinkedListTest::testDeepCopy() {
	SingleLinkedList list1;
	int size = 5;
	int array[size] = {10, 20, 30, 40, 50};
	putArrayIntoTestList(array, size, list1);

    SingleLinkedList list2;
    list2.deepCopy(list1);

	if(isDeepCopy(list1, list2) != true) {
		cout<<"reason: either copied node values are incorrect or shallow copied"<<endl;
		return false;
	}
	return true;
}

bool SingleLinkedListTest::testCopyConstructor() {
	SingleLinkedList list1;
	int size = 5;
	int array[size] = {10, 20, 30, 40, 50};
	putArrayIntoTestList(array, size, list1);

	SingleLinkedList list2(list1);

	if(isDeepCopy(list1, list2) != true) {
		cout<<"reason: either copy constructed node values are incorrect or shallow copied"<<endl;
		return false;
	}

	return true;
}


bool SingleLinkedListTest::testMoveConstructor() {
	
	int size = 2;
	int array[size] = {10, 20};

	SingleLinkedList list = std::move(SingleLinkedListTest::createSingleNodeList());
	if(isArrayInList(array, size, list) != true ) {
		cout<<"reason: move constructed node values are incorrect"<<endl;
		return false;
	}
	
	return true;
}


bool SingleLinkedListTest::testCopyAssignment() {
	SingleLinkedList list1;
	int size = 5;
	int array[size] = {10, 20, 30, 40, 50};
	putArrayIntoTestList(array, size, list1);

	SingleLinkedList list2;
	list2 = list1;

	if(isDeepCopy(list1, list2) != true) {
		cout<<"reason: either copy assigned node values are incorrect or shallow copied"<<endl;
		return false;
	}

	return true;
	
}


bool SingleLinkedListTest::testMoveAssignment() {

	int size = 2;
	int array[size] = {10, 20};
	
	SingleLinkedList list;
	list = std::move(SingleLinkedListTest::createSingleNodeList());
	
	if(isArrayInList(array, size, list) != true ) {
		cout<<"reason: either move assigned node values are incorrect"<<endl;
		return false;
	}

	return true;
}

bool isEqualArray(const int* array1, const int size1, const int* array2, const int size2) {
	if(size1 != size2) {
		return false;
	}
	for(int i=0; i<size1; i++) {
		if(array1[i] != array2[i]) {
			return false;
		}
	}
	return true;
}


bool isArrayInFile(const int* array, const int size, const char* file) {
	std::ifstream in(file);
	if(!file) {
		return false;
	}
	int count = 0;
	int element;
	while (in>>element) {
		if(count > (size-1) || array[count] != element) {
			return false;
		}
		count++;
	}
	in.close();
	return true;
}


/*
 * Test suite for assignment 3
 */
BOOST_AUTO_TEST_SUITE(assignment3_test_suite)

/*
 * Test case for single linked list.
 */	
BOOST_AUTO_TEST_CASE(single_linked_list) {

	/*
	 * Testing default constructor.
	 */

	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testDefaultConstructor(), "TEST: SingleLinkedList - default_constructor()");
	
	
	/*
	 * Testing size() function.
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testSize(), "TEST: SingleLinkedList - size()");
	

	/*
	 * Testing empty() function.
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testEmpty(), "TEST: SingleLinkedList - empty()");
	
	/*
	 * Testing show() function.
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testShow(), "TEST: SingleLinkedList - show()");
	
	/*
	 * Tessting search() function
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testSearch(), "TEST: SingleLinkedList - search() in list");
	

	/*
	 * Testing pushFront() function.
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testPushFront(), "TEST: SingleLinkedList - pushFront() into list.");
	

	/*
	 * Testing previousNode() function
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testPreviousNode(), "TEST: SingleLinkedList - previousNode()");


	/*
	 * Testing pushBack() function.
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testPushBack(), "TEST: SingleLinkedList - pushBack() into list.");
	

	/*
	 * Testing insertAfter() function.
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testInsertAfter(), "TEST: SingleLinkedList - insertAfter() into list.");
	

	/*
	 * Testing insertBefore() function.
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testInsertBefore(), "TEST: SingleLinkedList - insertBefore() into list.");
	

	/*
	 * Testing popFront() function.
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testPopFront(), "TEST: SingleLinkedList - popFront() from list.");
	

	/*
	 * Testing popBack() function.
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testPopBack(), "TEST: SingleLinkedList - popBack() from list.");
	

	/*
	 * Testing remove() function.
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testRemove(), "TEST: SingleLinkedList - remove() from list.");


	/*
	 * Testing front() function
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testFront(), "TEST: SingleLinkedList - front()");
	

	/*
	 * Testing back() function
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testBack(),"TEST: SingleLinkedList - back()");
	


	/*
	 * Testing clear() function
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testClear(), "TEST: SingleLinkedList - clear()");
	
	
	/*
	 * Testing array() function
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testArray(), "TEST: SingleLinkedList - array() from list");
	


	/*
	 * Testing equal() function
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testEqual(), "TEST: SingleLinkedList - equal() lists");


	/*
	 * Testing load() function
	 */
	BOOST_CHECK_MESSAGE( SingleLinkedListTest::testLoad(), "TEST: SingleLinkedList - load() into list");
	


	
	/*
	 * Testing save() function
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testSave(), "TEST: SingleLinkedList - save() list elements into file");


	/*
	 * Testing deepCopy() function
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testDeepCopy(), "TEST: SingleLinkedList - deepCopy()");


	/*
	 * Testing copy constructor
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testCopyConstructor(), "TEST: SingleLinkedList - copy-constructor()");


	/*
	 * Testing move constructor
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testMoveConstructor(), "TEST: SingleLinkedList - move-constructor()");


	/*
	 * Testing copy assignment
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testCopyAssignment(), "TEST: SingleLinkedList - copy-assignment()");


	/*
	 * Testing move assignment
	 */
	BOOST_CHECK_MESSAGE(SingleLinkedListTest::testMoveAssignment(), "TEST: SingleLinkedList - move-assignment()");
}



BOOST_AUTO_TEST_SUITE_END()

