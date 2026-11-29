/**
 * @file binarysearchtreetest.h
 * @author Humayun Kabir, Instructor, CSCI 161, VIU
 * @version 1.0.0
 * @date March 11, 2024
 *
 * Declares the protoype of BSTreeTest class that performs unit test on BSTree class functions.
 *
 */

#ifndef __BSTREE_INTERNAL_TEST_HEADER__
#define __BSTREE_INTERNAL_TEST_HEADER__

#include "singlelinkedlist.h"
#include "binarysearchtree.h"

class BSTreeTest {
    public:

		
		static void privateInsertKeys(BSTree& tree);

		static void publicInsertKeys(BSTree& tree);

		static bool isKeysInserted(const BSTree& tree);

		static BSTree createBST(); 

		static bool testDefaultConstructor();

		static bool testPrivateInsert();

		static bool testPrivateSearch();

		static bool testPrivateMinimum();

		static bool testPrivateMaximum();

		static bool testPrivateSuccessor();

		static bool testPrivatePredecessor();

		static bool isRemoveNonExistingNode(const BSTree& tree);

        static bool isRemoveLeafNode(const BSTree& tree); 

        static bool isRemoveNonLeafOneChildNode(const BSTree& tree);
		
        static bool isRemoveNonLeafTwoChildrenNode (const BSTree& tree);

		static bool testPrivateRemove();

		static bool testPrivatePreorder();

		static bool testPrivateInorder();

		static bool testPrivatePostorder();

		static bool isDeepCopy(const BSTNode* root1, const BSTNode* root2);

		static bool testPrivateCopy();
        
		static bool testPrivateEqual();
		
		static bool testPrivateEquivalent();

		static bool testCopyConstructor();

		static bool testMoveConstructor();

		static bool testCopyAssignment();

		static bool testMoveAssignment();

		static bool testIsEmpty();

		static bool testPublicInsert();

		static bool testPublicSearch();

		static bool testPublicMinimum();

		static bool testPublicMaximum();

		static bool testPublicSuccessor();

		static bool testPublicPredecessor();

		static bool testPublicRemove();

		static bool testPublicPreorder();

		static bool testPublicInorder();

		static bool testPublicPostorder();

		static bool testPublicClear();
        
		static bool testPublicEqual();
		
		static bool testPublicEquivalent();		
		
};

#endif