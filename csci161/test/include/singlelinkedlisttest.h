/**
 * @file singlelinkedlistest.h
 * @author Humayun Kabir, Instructor, CSCI 161, VIU
 * @version 1.0.0
 * @date March 11, 2024
 *
 * Declares the protoype of SingleLinkedListTest class that performs unit test on SingleLinkedList class functions.
 *
 */
 

#ifndef __SINGLE_LINKED_LIST_INTERNAL_TEST_HEADER__
#define __SINGLE_LINKED_LIST_INTERNAL_TEST_HEADER__

#include "singlelinkedlist.h"

class SingleLinkedListTest {
    public:
        
        static bool isArrayInList(const int* array, const int size, const SingleLinkedList& list);

        static void clearTestList(SingleLinkedList& list);

        static void putArrayIntoTestList(const int* array, const int size, SingleLinkedList& list);

        static SingleLinkedList createSingleNodeList(); 

        static bool testDefaultConstructor();

        static bool testSize();

        static bool testEmpty();

        static bool testShow();

        static bool testSearch();

        static bool testPreviousNode();

        static bool testPushFront();

        static bool testPushBack();

        static bool testInsertAfter();

        static bool testInsertBefore();

        static bool testPopFront();

        static bool testPopBack();

        static bool testRemove();

        static bool testFront();

        static bool testBack();

        static bool testClear();

        static bool testArray();

        static bool testEqual();

        static bool testLoad();

        static bool testSave();

        static bool isDeepCopy(SingleLinkedList& list1, SingleLinkedList& list2);

        static bool testDeepCopy();

        static bool testCopyConstructor();

        static bool testMoveConstructor();

        static bool testCopyAssignment();
        
        static bool testMoveAssignment();
       
};


#endif
