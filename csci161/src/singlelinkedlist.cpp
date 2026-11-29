/**
 * @file singlelinkedlist.cpp
 * @author Name, Student Number, Section, CSCI 161, VIU
 * @version 1.0.0
 * @date July 15, 2020
 *
 * Implement the functions of SingleLinkedList class defined in singlelinkedlist.h header file.
 *
 */
 

/*
 * Include library header files.
 */

/*
 * Include custom header files.
 */


//Start with a stub function definition for each prototyped function in order to avoid 
//compiler errors. 


#include "singlelinkedlist.h"
#include <iostream>

using namespace std;

SingleLinkedListNode::SingleLinkedListNode(int value) {
    this->data = value;
    this->next = nullptr;
}

SingleLinkedList::SingleLinkedList() {
    head = nullptr;
}

SingleLinkedList::~SingleLinkedList() {
    clear();
}

bool SingleLinkedList::empty() const {
    return head == nullptr;
}

int SingleLinkedList::size() const {
    int count = 0;
    SingleLinkedListNode* temp = head;
    while (temp != nullptr) {
        count++;
        temp = temp->next;
    }
    return count;
}

void SingleLinkedList::pushfront(int value) {
    SingleLinkedListNode* newNode = new SingleLinkedListNode(value);
    newNode->next = head;
    head = newNode;
}

void SingleLinkedList::pushback(int value) {
    SingleLinkedListNode* newNode = new SingleLinkedListNode(value);
    if (head == nullptr) {
        head = newNode;
        return;
    }
    SingleLinkedListNode* temp = head;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void SingleLinkedList::show() const {
    SingleLinkedListNode* temp = head;
    while (temp != nullptr) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

void SingleLinkedList::clear() {
    while (!empty()) {
        popfront();
    }
}

void SingleLinkedList::popfront() {
    if (head == nullptr) return;
    SingleLinkedListNode* temp = head;
    head = head->next;
    delete temp;
}

void SingleLinkedList::popback() {
    if (head == nullptr) return;
    if (head->next == nullptr) {
        delete head;
        head = nullptr;
        return;
    }
    SingleLinkedListNode* temp = head;
    while (temp->next->next != nullptr) {
        temp = temp->next;
    }
    delete temp->next;
    temp->next = nullptr;
}

