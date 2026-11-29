/**
 * @file binarysearchtree.cpp
 * @Sungho Park, 664 982 691, SectionS25N05, CSCI 161, VIU
 * @version 1.0.0
 * @date July 15, 2020
 *
 * Implement the functions of BinarySearchTree class defined in binarysearchtree.h header file.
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

#include "binarysearchtree.h"
#include <iostream>

using namespace std;

BSTNode::BSTNode(int value) {
    this->data = value;
    this->left = nullptr;
    this->right = nullptr;
}

BSTree::BSTree() {
    root = nullptr;
}

BSTree::~BSTree() {
    clear();
}

void BSTree::insert(int value) {
    root = insert(root, value);
}

BSTNode* BSTree::insert(BSTNode* node, int value) {
    if (node == nullptr) {
        return new BSTNode(value);
    }
    if (value < node->data) {
        node->left = insert(node->left, value);
    } else if (value > node->data) {
        node->right = insert(node->right, value);
    }
    return node;
}

bool BSTree::search(int value) const {
    return search(root, value);
}

bool BSTree::search(BSTNode* node, int value) const {
    if (node == nullptr) {
        return false;
    }
    if (node->data == value) {
        return true;
    }
    if (value < node->data) {
        return search(node->left, value);
    } else {
        return search(node->right, value);
    }
}

void BSTree::remove(int value) {
    root = remove(root, value);
}

BSTNode* BSTree::remove(BSTNode* node, int value) {
    if (node == nullptr) {
        return nullptr;
    }
    if (value < node->data) {
        node->left = remove(node->left, value);
    } else if (value > node->data) {
        node->right = remove(node->right, value);
    } else {
        if (node->left == nullptr) {
            BSTNode* temp = node->right;
            delete node;
            return temp;
        } else if (node->right == nullptr) {
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }
        BSTNode* temp = minimum(node->right);
        node->data = temp->data;
        node->right = remove(node->right, temp->data);
    }
    return node;
}

BSTNode* BSTree::minimum(BSTNode* node) const {
    while (node->left != nullptr) {
        node = node->left;
    }
    return node;
}

BSTNode* BSTree::maximum(BSTNode* node) const {
    while (node->right != nullptr) {
        node = node->right;
    }
    return node;
}

void BSTree::clear() {
    clear(root);
    root = nullptr;
}

void BSTree::clear(BSTNode* node) {
    if (node == nullptr) {
        return;
    }
    clear(node->left);
    clear(node->right);
    delete node;
}

void BSTree::inorder() const {
    inorder(root);
    cout << endl;
}

void BSTree::inorder(BSTNode* node) const {
    if (node == nullptr) {
        return;
    }
    inorder(node->left);
    cout << node->data << " ";
    inorder(node->right);
}


