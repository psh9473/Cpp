/**
 * @file binarysearchtreetest.cpp
 * @author Humayun Kabir, Instructor, CSCI 161, VIU
 * @version 1.0.1
 * @date March 11, 2024
 *
 * Performs unit tests on the functions of BinarySearchTree class.
 *
 */


#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE assignment3_binary_search_tree

#include <boost/test/unit_test.hpp>

#include <iostream>
#include "singlelinkedlist.h"
#include "binarysearchtree.h"
#include "binarysearchtreetest.h"

using namespace std;

bool isEqualElements(const int* array1, const int* array2, const int size) {
	for(int i=0; i<size; i++) {
		if(array1[i] != array2[i]) {
			return false;
		}
	}
	return true;
}


void BSTreeTest::privateInsertKeys(BSTree& tree) {
	int keys[] = {15, 6, 18, 3, 7, 17, 20, 2, 4, 13, 9, 14};
	int size = 12;
    for(int i=0; i<size; i++ ) {
		BSTree::insert(tree._root, keys[i]);
    }
}


void BSTreeTest::publicInsertKeys(BSTree& tree) {
	int keys[] = {15, 6, 18, 3, 7, 17, 20, 2, 4, 13, 9, 14};
	int size = 12;
    for(int i=0; i<size; i++ ) {
		tree.insert(keys[i]);
    }
}


bool BSTreeTest::isKeysInserted(const BSTree& tree) {
            BSTNode* root = tree._root;
            return (root != 0 && root->_key == 15 && 
				root->_left != 0 && root->_left->_key == 6 && 
				root->_left->_left != 0 && root->_left->_left->_key == 3 &&
				root->_left->_left->_left != 0 &&
				root->_left->_left->_left->_key == 2 &&
				root->_left->_left->_left->_left == 0 &&
				root->_left->_left->_left->_right == 0 &&
				root->_left->_left->_right != 0 &&
				root->_left->_left->_right->_key == 4 &&
				root->_left->_left->_right->_left == 0 && 
				root->_left->_left->_right->_right == 0 &&
				root->_left->_right != 0 &&
				root->_left->_right->_key == 7 &&
				root->_left->_right->_left == 0 &&
				root->_left->_right->_right != 0 &&
				root->_left->_right->_right->_key == 13 &&
				root->_left->_right->_right->_left != 0 &&
				root->_left->_right->_right->_left->_key == 9 &&
				root->_left->_right->_right->_left->_left == 0 &&
				root->_left->_right->_right->_left->_right == 0 &&
				root->_left->_right->_right->_right != 0 &&
				root->_left->_right->_right->_right->_key == 14 &&
				root->_left->_right->_right->_right->_left == 0 &&
				root->_left->_right->_right->_right->_right == 0 &&
				root->_right != 0 && root->_right->_key == 18 &&
				root->_right->_left != 0 && root->_right->_left->_key == 17 &&
				root->_right->_left->_left == 0 &&
				root->_right->_left->_right == 0 &&
				root->_right->_right != 0 &&
				root->_right->_right->_key == 20 &&
				root->_right->_right->_left == 0 &&
				root->_right->_right->_right == 0) ;
        }


BSTree BSTreeTest::createBST() {
	BSTree tree;
	privateInsertKeys(tree);
	return tree;
}



bool BSTreeTest::testDefaultConstructor() {
	BSTree tree;
	if(tree._root != nullptr) {
		return false;
	}
	return true;
}


bool BSTreeTest::testPrivateInsert() {
	BSTree tree;
	privateInsertKeys(tree);
	return isKeysInserted(tree);
}


bool BSTreeTest::testPrivateSearch() {
	BSTree tree;
	privateInsertKeys(tree);
	int searchKey = 22;
	BSTNode* node = BSTree::search(tree._root, searchKey);
    if(node != nullptr) {
		cout<<"reason: does not return nullptr when searching a non-existing key"<<endl;
        return false;
    }
	node = nullptr;
    searchKey = 13;
    node = BSTree::search(tree._root, searchKey);
    if(node == nullptr || node->_key != searchKey) {
        cout<<"reason: does not return non-nullptr or correct node when searching an existing key"<<endl;
		return false;
    }
	return true;
}


bool BSTreeTest::testPrivateMinimum() {
	BSTree tree;
	privateInsertKeys(tree);
	BSTNode* node = BSTree::minimum(tree._root);
    if (node == nullptr || node->_key != 2) {
		cout<<"reason: does not return non-nullptr or correct minimum node"<<endl;
		return false;
	}
	return true;
}


bool BSTreeTest::testPrivateMaximum() {
	BSTree tree;
	privateInsertKeys(tree);
	BSTNode* node = BSTree::maximum(tree._root);
    if (node == nullptr || node->_key != 20) {
		cout<<"reason: does not return non-nullptr or correct maximum node"<<endl;
		return false;
	}
	return true;
}


bool BSTreeTest::testPrivateSuccessor() {
	BSTree tree;
	privateInsertKeys(tree);
	BSTNode* node = BSTree::successor(tree._root);
    if (node == nullptr || node->_key != 17) {
		cout<<"reason: does not return non-nullptr or correct successor node"<<endl;
		return false;
	}
	return true;
}


bool BSTreeTest::testPrivatePredecessor() {
	BSTree tree;
	privateInsertKeys(tree);
	BSTNode* node = BSTree::predecessor(tree._root);
    if (node == nullptr || node->_key != 14) {
		cout<<"reason: does not return non-nullptr or correct predecessor node"<<endl;
		return false;
	}
	return true;
}


bool BSTreeTest::isRemoveNonExistingNode(const BSTree& tree) {
            BSTNode* root = tree._root;

            return (root != 0 && root->_key == 15 && 
				root->_left != 0 && root->_left->_key == 6 && 
				root->_left->_left != 0 && root->_left->_left->_key == 3 &&
				root->_left->_left->_left != 0 &&
				root->_left->_left->_left->_key == 2 &&
				root->_left->_left->_left->_left == 0 &&
				root->_left->_left->_left->_right == 0 &&
				root->_left->_left->_right != 0 &&
				root->_left->_left->_right->_key == 4 &&
				root->_left->_left->_right->_left == 0 && 
				root->_left->_left->_right->_right == 0 &&
				root->_left->_right != 0 &&
				root->_left->_right->_key == 7 &&
				root->_left->_right->_left == 0 &&
				root->_left->_right->_right != 0 &&
				root->_left->_right->_right->_key == 13 &&
				root->_left->_right->_right->_left != 0 &&
				root->_left->_right->_right->_left->_key == 9 &&
				root->_left->_right->_right->_left->_left == 0 &&
				root->_left->_right->_right->_left->_right == 0 &&
				root->_left->_right->_right->_right != 0 &&
				root->_left->_right->_right->_right->_key == 14 &&
				root->_left->_right->_right->_right->_left == 0 &&
				root->_left->_right->_right->_right->_right == 0 &&
				root->_right != 0 && root->_right->_key == 18 &&
				root->_right->_left != 0 && root->_right->_left->_key == 17 &&
				root->_right->_left->_left == 0 &&
				root->_right->_left->_right == 0 &&
				root->_right->_right != 0 &&
				root->_right->_right->_key == 20 &&
				root->_right->_right->_left == 0 &&
				root->_right->_right->_right == 0);
}


bool BSTreeTest::isRemoveLeafNode(const BSTree& tree) {
            BSTNode* root = tree._root;
            return (root != 0 && root->_key == 15 && 
				root->_left != 0 && root->_left->_key == 6 && 
				root->_left->_left != 0 && root->_left->_left->_key == 3 &&
				root->_left->_left->_left != 0 &&
				root->_left->_left->_left->_key == 2 &&
				root->_left->_left->_left->_left == 0 &&
				root->_left->_left->_left->_right == 0 &&
				root->_left->_left->_right == 0 &&
				root->_left->_right != 0 &&
				root->_left->_right->_key == 7 &&
				root->_left->_right->_left == 0 &&
				root->_left->_right->_right != 0 &&
				root->_left->_right->_right->_key == 13 &&
				root->_left->_right->_right->_left != 0 &&
				root->_left->_right->_right->_left->_key == 9 &&
				root->_left->_right->_right->_left->_left == 0 &&
				root->_left->_right->_right->_left->_right == 0 &&
				root->_left->_right->_right->_right != 0 &&
				root->_left->_right->_right->_right->_key == 14 &&
				root->_left->_right->_right->_right->_left == 0 &&
				root->_left->_right->_right->_right->_right == 0 &&
				root->_right != 0 && root->_right->_key == 18 &&
				root->_right->_left != 0 && root->_right->_left->_key == 17 &&
				root->_right->_left->_left == 0 &&
				root->_right->_left->_right == 0 &&
				root->_right->_right != 0 &&
				root->_right->_right->_key == 20 &&
				root->_right->_right->_left == 0 &&
				root->_right->_right->_right == 0);
}


bool BSTreeTest::isRemoveNonLeafOneChildNode(const BSTree& tree) {
            BSTNode* root = tree._root;
            return (root != 0 && root->_key == 15 && 
				root->_left != 0 && root->_left->_key == 6 && 
				root->_left->_left != 0 && root->_left->_left->_key == 3 &&
				root->_left->_left->_left != 0 &&
				root->_left->_left->_left->_key == 2 &&
				root->_left->_left->_left->_left == 0 &&
				root->_left->_left->_left->_right == 0 &&
				root->_left->_left->_right == 0 &&
				root->_left->_right != 0 &&
				root->_left->_right->_key == 13 &&
				root->_left->_right->_left != 0 &&
				root->_left->_right->_left->_key == 9 &&
				root->_left->_right->_left->_left == 0 &&
				root->_left->_right->_left->_right == 0 &&
				root->_left->_right->_right != 0 &&
				root->_left->_right->_right->_key == 14 &&
				root->_left->_right->_right->_left == 0 &&
				root->_left->_right->_right->_right == 0 &&
				root->_right != 0 && root->_right->_key == 18 &&
				root->_right->_left != 0 && root->_right->_left->_key == 17 &&
				root->_right->_left->_left == 0 &&
				root->_right->_left->_right == 0 &&
				root->_right->_right != 0 &&
				root->_right->_right->_key == 20 &&
				root->_right->_right->_left == 0 &&
				root->_right->_right->_right == 0);
}


bool BSTreeTest::isRemoveNonLeafTwoChildrenNode (const BSTree& tree) {
            BSTNode* root = tree._root;
            return (root != 0 && root->_key == 15 && 
				root->_left != 0 && root->_left->_key == 6 && 
				root->_left->_left != 0 && root->_left->_left->_key == 3 &&
				root->_left->_left->_left != 0 &&
				root->_left->_left->_left->_key == 2 &&
				root->_left->_left->_left->_left == 0 &&
				root->_left->_left->_left->_right == 0 &&
				root->_left->_left->_right == 0 &&
				root->_left->_right != 0 &&
				root->_left->_right->_key == 13 &&
				root->_left->_right->_left != 0 &&
				root->_left->_right->_left->_key == 9 &&
				root->_left->_right->_left->_left == 0 &&
				root->_left->_right->_left->_right == 0 &&
				root->_left->_right->_right != 0 &&
				root->_left->_right->_right->_key == 14 &&
				root->_left->_right->_right->_left == 0 &&
				root->_left->_right->_right->_right == 0 &&
				root->_right != 0 && root->_right->_key == 20 &&
				root->_right->_left != 0 && root->_right->_left->_key == 17 &&
				root->_right->_left->_left == 0 &&
				root->_right->_left->_right == 0 &&
				root->_right->_right == 0 );
}



bool BSTreeTest::testPrivateRemove() {
	BSTree tree;
	privateInsertKeys(tree);

	BSTree::remove(tree._root, 22);
	if(isRemoveNonExistingNode(tree) != true) {
		cout<<"reason: behaves incorrectly when removing a non-existent node"<<endl;
		return false;
	}

	BSTree::remove(tree._root, 4);
    if(isRemoveLeafNode(tree) != true) {
		cout<<"reason: behaves incorrectly when removing a leaf node"<<endl;
		return false;
	}

	BSTree::remove(tree._root, 7);
    if(isRemoveNonLeafOneChildNode(tree) != true ) {
		cout<<"reason: behaves incorrectly when removing a non-leaf one child node"<<endl;
		return false;
	}

	BSTree::remove(tree._root, 18);
    if(isRemoveNonLeafTwoChildrenNode(tree) != true ) {
		cout<<"reason: behaves incorrectly when removing a non-leaf two children node"<<endl;
		return false;
	}
	return true;
}



bool BSTreeTest::testPrivatePreorder() {
	BSTree tree;
	privateInsertKeys(tree);

	const int size = 12;
	const int preorder[size] = {15, 6, 3, 2, 4, 7, 13, 9, 14, 18, 17, 20};
	SingleLinkedList* traversal = new SingleLinkedList();
    BSTree::preorder(tree._root, traversal);
	const int* traversalArray = traversal->array();
	int traversalSize = traversal->size();
	delete traversal;
	if(traversalArray == nullptr || traversalSize != size ||
		isEqualElements(traversalArray, preorder, size) != true ) {
			cout<<"reason: incorrect preorder traversal"<<endl;
			return false;
	}
	return true;
}


bool BSTreeTest::testPrivateInorder() {
	BSTree tree;
	privateInsertKeys(tree);

	const int size = 12;
	const int inorder[] = {2, 3, 4, 6, 7, 9, 13, 14, 15, 17, 18, 20};
	SingleLinkedList* traversal = new SingleLinkedList();
    BSTree::inorder(tree._root, traversal);
	const int* traversalArray = traversal->array();
	int traversalSize = traversal->size();
	delete traversal;
	if(traversalArray == nullptr || traversalSize != size ||
		isEqualElements(traversalArray, inorder, size) != true ) {
			cout<<"reason: incorrect inorder traversal"<<endl;
			return false;
	}
	return true;
}


bool BSTreeTest::testPrivatePostorder() {
	BSTree tree;
	privateInsertKeys(tree);

	const int size = 12;
	const int postorder[] = {2, 4, 3, 9, 14, 13, 7, 6, 17, 20, 18, 15 };
	SingleLinkedList* traversal = new SingleLinkedList();
    BSTree::postorder(tree._root, traversal);
	const int* traversalArray = traversal->array();
	int traversalSize = traversal->size();
	delete traversal;
	if(traversalArray == nullptr || traversalSize != size ||
		isEqualElements(traversalArray, postorder, size) != true ) {
			cout<<"reason: incorrect postorder traversal"<<endl;
			return false;
	}
	return true;
}

bool BSTreeTest::isDeepCopy(const BSTNode* root1, const BSTNode* root2) {
	if(root1 == nullptr && root2 == nullptr) {
		return true;
	}
	if(root1 == nullptr && root2 != nullptr) {
		return false;
	}
	if(root1 != nullptr && root2 == nullptr) {
		return false;
	}
	
	if(root1->_key != root2->_key || root1 == root2) {
			return false;
	}

	return isDeepCopy(root1->_left, root2->_left) &&
		   isDeepCopy(root1->_right, root2->_right);
	
}


bool BSTreeTest::testPrivateCopy() {
	BSTree tree1;
	privateInsertKeys(tree1);
	BSTree tree2;
	BSTree::deepCopy(tree2._root, tree1._root);
	if(isDeepCopy(tree1._root, tree2._root) != true) {
		cout<<"reason: does not copy the keys or shallow copied the keys"<<endl;
		return false;
	}
	return true;
}


bool BSTreeTest::testPrivateEqual() {
	BSTree tree1;
	BSTree tree2;
	if(BSTree::equal(tree1._root, tree2._root) != true) {
		cout<<"reason: two empty binary search trees are not equal"<<endl;
		return false;
	}
	privateInsertKeys(tree1);
	privateInsertKeys(tree2);
	if(BSTree::equal(tree1._root, tree2._root) != true) {
		cout<<"reason: two equal binary search trees are not equal"<<endl;
		return false;
	}
	tree2.insert(tree2._root, 21);
	if(BSTree::equal(tree1._root, tree2._root) == true) {
		cout<<"reason: two non-equal binary search trees are equal"<<endl;
		return false;
	}
	return true;
}



bool BSTreeTest::testPrivateEquivalent() {
	BSTree tree1;
	privateInsertKeys(tree1);

	const int size = 12;
	const int inorder[] = {2, 3, 4, 6, 7, 9, 13, 14, 15, 17, 18, 20};
	BSTree tree2;
	for( int i =0; i<size; i++) {
		BSTree::insert(tree2._root, inorder[i]);
	}
	if(BSTree::equivalent(tree1._root, tree2._root) != true) {
		cout<<"reason: two equivalent binary search trees are not equivalent"<<endl;
		return false;
	}

	const int preorder[size] = {15, 6, 3, 2, 5, 7, 13, 10, 14, 19, 17, 20};
	BSTree tree3;
	for( int i =0; i<size; i++) {
		BSTree::insert(tree3._root, preorder[i]);
	}
	if(BSTree::equivalent(tree1._root, tree3._root) == true) {
		cout<<"reason: two non-equivalent binary search trees are equivalent"<<endl;
		return false;
	}
	return true;
}


bool BSTreeTest::testCopyConstructor() {
	BSTree tree1;
	privateInsertKeys(tree1);
	BSTree tree2(tree1);
	if(isDeepCopy(tree1._root, tree2._root) != true) {
		cout<<"reason: does not copy constructed the keys or shallow copied the keys"<<endl;
		return false;
	}
	return true;
}


bool BSTreeTest::testMoveConstructor() {
	BSTree tree = std::move(createBST());
	if(tree._root == nullptr || isKeysInserted(tree) != true) {
		cout<<"reason: does not move constructed the keys"<<endl;
		return false;
	}
	return true;
}


bool BSTreeTest::testCopyAssignment() {
	BSTree tree1;
	privateInsertKeys(tree1);
	BSTree tree2;
	tree2 = tree1;
	if(isDeepCopy(tree1._root, tree2._root) != true) {
		cout<<"reason: does not copy assigned the keys or shallow copied the keys"<<endl;
		return false;
	}
	return true;
}


bool BSTreeTest::testMoveAssignment() {
	BSTree tree;
	tree = std::move(createBST());
	if(tree._root == nullptr || isKeysInserted(tree) != true) {
		cout<<"reason: does not move assigned the keys"<<endl;
		return false;
	}
	return true;
} 


bool BSTreeTest::testIsEmpty() {
	BSTree tree;
	if(tree.isEmpty() != true) {
		cout<<"reason: empty is not true for an empty binary search tree"<<endl;
		return false;
	}
	privateInsertKeys(tree);
	if(tree.isEmpty() != false) {
		cout<<"reason: empty is not false for a non-empty binary search tree"<<endl;
		return false;
	}
	return true;
}


bool BSTreeTest::testPublicInsert() {
	BSTree tree;
	publicInsertKeys(tree);
	if(tree._root == nullptr || isKeysInserted(tree) != true) {
		cout<<"reason: does not insert the keys correctly"<<endl;
		return false;
	}
	return true;
}


bool BSTreeTest::testPublicSearch() {
	BSTree tree;
	privateInsertKeys(tree);
	int searchKey = 22;
	const BSTNode* node = tree.search(searchKey);
    if(node != nullptr) {
		cout<<"reason: does not return nullptr when searching a non-existing key"<<endl;
        return false;
    }
	node = nullptr;
    searchKey = 13;
    node = tree.search(searchKey);
    if(node == nullptr || node->_key != searchKey) {
        cout<<"reason: does not return non-nullptr node and correct key when searching an existing key"<<endl;
        return false;
    }
	return true;
}


bool BSTreeTest::testPublicMinimum() {
	BSTree tree;
	privateInsertKeys(tree);
	if (tree.minimum() != 2) {
		cout<<"reason: does not return the correct minimum key from the tree"<<endl;
		return false;
	}
	return true;
}


bool BSTreeTest::testPublicMaximum() {
	BSTree tree;
	privateInsertKeys(tree);
    if (tree.maximum() != 20) {
		cout<<"reason: does not return the correct maximum key from the tree"<<endl;
		return false;
	}
	return true;
}


bool BSTreeTest::testPublicSuccessor()  {
	BSTree tree;
	privateInsertKeys(tree);
    if (tree.successor(15) != 17) {
		cout<<"reason: does not return the correct successor key from the tree"<<endl;
		return false;
	}
	return true;
}


bool BSTreeTest::testPublicPredecessor()  {
	BSTree tree;
	privateInsertKeys(tree);
    if (tree.predecessor(15) != 14) {
		cout<<"reason: does not return the correct predecessor key from the tree"<<endl;
		return false;
	}
	return true;
}


bool BSTreeTest::testPublicRemove() {
	BSTree tree;
	privateInsertKeys(tree);

	tree.remove(22);
	if(isRemoveNonExistingNode(tree) != true) {
		cout<<"reason: does not behave correctly when removing a non-existing key from the tree"<<endl;
		return false;
	}

	tree.remove(4);
    if(isRemoveLeafNode(tree) != true) {
		cout<<"reason: does not behave correctly when removing a leaf node from the tree"<<endl;
		return false;
	}

	tree.remove(7);
    if(isRemoveNonLeafOneChildNode(tree) != true ) {
		cout<<"reason: does not behave correctly when removing a non-leaf one child node from the tree"<<endl;
		return false;
	}

	tree.remove(18);
    if(isRemoveNonLeafTwoChildrenNode(tree) != true ) {
		cout<<"reason: does not behave correctly when removing a non-leaf two children node from the tree"<<endl;
		return false;
	}
	return true;
}


bool BSTreeTest::testPublicPreorder() {
	BSTree tree;
	privateInsertKeys(tree);

	const int size = 12;
	const int preorder[size] = {15, 6, 3, 2, 4, 7, 13, 9, 14, 18, 17, 20};
	const SingleLinkedList* traversal = tree.preorder();
	if(traversal == nullptr) {
		cout<<"reason: returns nullptr when preorder traversed"<<endl;
		return false;
	}
	const int* traversalArray = traversal->array();
	int traversalSize = traversal->size();
	delete traversal;
	if(traversalArray == nullptr || traversalSize != size ||
		isEqualElements(traversalArray, preorder, size) != true ) {
			cout<<"reason: incorrect preorder keys of the tree"<<endl;
			return false;
	}
	return true;
}


bool BSTreeTest::testPublicInorder() {
	BSTree tree;
	privateInsertKeys(tree);

	const int size = 12;
	const int inorder[] = {2, 3, 4, 6, 7, 9, 13, 14, 15, 17, 18, 20};
	const SingleLinkedList* traversal = tree.inorder();
	if(traversal == nullptr) {
		cout<<"reason: returns nullptr when inorder traversed"<<endl;
		return false;
	}
	const int* traversalArray = traversal->array();
	int traversalSize = traversal->size();
	delete traversal;
	if(traversalArray == nullptr || traversalSize != size ||
		isEqualElements(traversalArray, inorder, size) != true ) {
			cout<<"reason: incorrect inorder keys of the tree"<<endl;
			return false;
	}
	return true;
}


bool BSTreeTest::testPublicPostorder() {
	BSTree tree;
	privateInsertKeys(tree);

	const int size = 12;
	const int postorder[] = {2, 4, 3, 9, 14, 13, 7, 6, 17, 20, 18, 15 };
	const SingleLinkedList* traversal = tree.postorder();
	if(traversal == nullptr) {
		cout<<"reason: returns nullptr when postorder traversed"<<endl;
		return false;
	}
	const int* traversalArray = traversal->array();
	int traversalSize = traversal->size();
	delete traversal;
	if(traversalArray == nullptr || traversalSize != size ||
		isEqualElements(traversalArray, postorder, size) != true ) {
			cout<<"reason: incorrect postorder keys of the tree"<<endl;
			return false;
	}
	return true;
}


bool BSTreeTest::testPublicClear() {
	BSTree tree;
	privateInsertKeys(tree);
	tree.clear();
	if(tree._root != nullptr) {
		cout<<"reason: not removed all the nodes from the binary search tree"<<endl;
		return false;
	}
	return true;
}


bool BSTreeTest::testPublicEqual() {
	BSTree tree1;
	BSTree tree2;
	if(tree1.equal(tree2) != true) {
		cout<<"reason: two empty trees are not equal"<<endl;
		return false;
	}
	privateInsertKeys(tree1);
	privateInsertKeys(tree2);
	if(tree1.equal(tree2) != true) {
		cout<<"reason: two non-empty equal trees are not equal"<<endl;
		return false;
	}
	tree2.insert(21);
	if(tree1.equal(tree2) == true) {
		cout<<"reason: two non-empty non-equal trees are equal"<<endl;
		return false;
	}
	return true;
}


bool BSTreeTest::testPublicEquivalent() {
	BSTree tree1;
	privateInsertKeys(tree1);

	const int size = 12;
	const int inorder[] = {2, 3, 4, 6, 7, 9, 13, 14, 15, 17, 18, 20};
	BSTree tree2;
	for( int i =0; i<size; i++) {
		BSTree::insert(tree2._root, inorder[i]);
	}
	if(tree1.equivalent(tree2) != true) {
		cout<<"reason: two non-empty equivalent trees are not equivalent"<<endl;
		return false;
	}

	const int preorder[size] = {15, 6, 3, 2, 5, 7, 13, 10, 14, 19, 17, 20};
	BSTree tree3;
	for( int i =0; i<size; i++) {
		BSTree::insert(tree3._root, preorder[i]);
	}
	if(tree1.equivalent(tree3) == true) {
		cout<<"reason: two non-empty non-equivalent trees are equivalent"<<endl;
		return false;
	}
	return true;
}




/*
 * Test suite for BinarySearchTree class
 */
BOOST_AUTO_TEST_SUITE(assignment3_test_suite)


/**
 * Test case to test functions of binary search tree.
 */
BOOST_AUTO_TEST_CASE(binary_search_tree) {

	
	/*
	 * Testing default constructor
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testDefaultConstructor(), "TEST: BinarySearchTree - default_constructor()");

	/*
	 * Testis isEmpty() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testIsEmpty(), "TEST: BinarySearchTree - isEmpty()");

	/*
	 * Testing private insert() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPrivateInsert(),"TEST: BinarySearchTree - insert(node, key)");
	

	/*
	 * Testing private search() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPrivateSearch(), "TEST: BinarySearchTree - search(node, key)");

	/*
	 * Testing private minimum() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPrivateMinimum(), "TEST: BinarySearchTree - minimum(node)");

	/*
	 * Testing private maximum() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPrivateMaximum(), "TEST: BinarySearchTree - maximum(node)");

	
	/*
	 * Testing private successor() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPrivateSuccessor(), "TEST: BinarySearchTree - successor(node)");
	
	
	/*
	 * Testing private predecessor() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPrivatePredecessor(), "TEST: BinarySearchTree - predecessor(node)");
	
	
	/*
	 * Testing private remove() functuon
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPrivateRemove(), "TEST: BinarySearchTree - remove(node, key)");


	
	/*
	 * Testing private preorder() function
	 */
	BOOST_CHECK_MESSAGE( BSTreeTest::testPrivatePreorder(), "TEST: BinarySearchTree - preorder(node)");
	
	
	/*
	 * Testing private inorder() function
	 */
	BOOST_CHECK_MESSAGE( BSTreeTest::testPrivateInorder(), "TEST: BinarySearchTree - inorder(node)");

		
	/*
	 * Testing private postorder() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPrivatePostorder(), "TEST: BinarySearchTree - postorder(node)");


	/*
	 * Testing private copy() function
	 */
	
	BOOST_CHECK_MESSAGE(BSTreeTest::testPrivateCopy(), "TEST: BinarySearchTree - deepCopy(root1, root2)");
	


	/*
	 * Testing private equal() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPrivateEqual(), "TEST: BinarySearchTree - equal(root1, root2)");
	

	/*
	 * Testing private equivalent() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPrivateEquivalent(), "TEST: BinarySearchTree - equivalent(root1, root2)");
	

	/*
	 * Testing copy constructor
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testCopyConstructor(), "TEST: BinarySearchTree - copy-constructor()");
	

	/*
	 * Testing move constructor
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testMoveConstructor(), "TEST: BinarySearchTree - move-constructor()");
	

	/*
	 * Testing copy assignment
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testCopyAssignment(), "TEST: BinarySearchTree - copy-assignment()");
	

	/*
	 * Testing move assignment
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testMoveAssignment(), "TEST: BinarySearchTree - move-assignment()");


	/*
	 * Testing insert() function
	 */
	BOOST_CHECK_MESSAGE( BSTreeTest::testPublicInsert(), "TEST: BinarySearchTree - insert()");
	

	/*
	 * Testing search() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPublicSearch(), "TEST: BinarySearchTree - search()");


	/*
	 * Testing minumum() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPublicMinimum(),"TEST: BinarySearchTree - minimum()");
       
	/*
	 * Testing maximum() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPublicMaximum(), "TEST: BinarySearchTree - maximum()");
       
	
	/*
	 * Testing successor() function
	 */
	
	BOOST_CHECK_MESSAGE(BSTreeTest::testPublicSuccessor(), "TEST: BinarySearchTree - successor()");
       
	/*
	 * Testing predecessor() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPublicPredecessor(), "TEST: BinarySearchTree - predecessor()");


	/*
	 * Trsting remove() function
	 */
	
	BOOST_CHECK_MESSAGE(BSTreeTest::testPublicRemove(), "TEST: BinarySearchTree - remove()");

	/*
	 * Testing preorder() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPublicPreorder(), "TEST: BinarySearchTree - preorder()");

	
	/*
	 * Testing inorder() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPublicInorder(), "TEST: BinarySearchTree - inorder()");

	
	/*
	 * Testing postorder() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPublicPostorder(), "TEST: BinarySearchTree - postorder()");

	
	/*
	 * Testing clear() function
	 */
	
	BOOST_CHECK_MESSAGE(BSTreeTest::testPublicClear(), "TEST: BinarySearchTree - clear()");
	

	/*
	 * Testing equal() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPublicEqual(), "TEST: BinarySearchTree - equal()");
	
	
	/*
	 * Testing equivalent() function
	 */
	BOOST_CHECK_MESSAGE(BSTreeTest::testPublicEquivalent(), "TEST: BinarySearchTree - equivalent()");
	
}



BOOST_AUTO_TEST_SUITE_END()


