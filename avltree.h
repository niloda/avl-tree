/* avltree.h - AVL tree library */

/*
   Copyright 2020 Danilo Pala

   Licensed under the Apache License, Version 2.0 (the "License");
   you may not use this file except in compliance with the License.
   You may obtain a copy of the License at

       http://www.apache.org/licenses/LICENSE-2.0

   Unless required by applicable law or agreed to in writing, software
   distributed under the License is distributed on an "AS IS" BASIS,
   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
   See the License for the specific language governing permissions and
   limitations under the License
*/

#ifdef __cplusplus
extern "C" {
#endif

#ifndef AVLTREE_H
#define AVLTREE_H

#ifndef Max
  #define Max(x,y) ((x)>(y) ? (x) : (y))
#endif /* Max() */

/* implementation of an AVL tree with explicit heights */

typedef struct avlNode *AvlTree;

/* empty avl tree is just a null pointer */

#define EMPTY_TREE (0)

/* implementation of an AVL tree with explicit heights */
typedef struct avlNode {
    struct avlNode *left;
    struct avlNode *right;
    int height;
} AvlNode;

typedef int (*avlCompare)(const AvlNode*, const void*);
typedef int (*avlCallback)(const AvlNode*, void*);
 
/*******************************************************************************
* avlTreeHeightGet - get the height of a node
*
* This function return the height of a node in the tree.
*
* PARAMETERS:
*   node:  pointer to the node
*
* RETURNS: returns the height of the node
*/
int avlTreeHeightGet(const AvlNode* node);

/*******************************************************************************
* avlSearch - search a specific node in the tree
*
* This function looks in the tree for the node that matches <key>.
*
* PARAMETERS:
*   tree:    pointer to the root node
*   key:     sorting key
*   compare: function used to compare sorting keys
*
* RETURNS: return pointer to the found node
*          NULL if no node has been found
*/
AvlNode* avlSearch(AvlTree tree, void* key, avlCompare compare);

/*******************************************************************************
* avlFirstGet - find a node with lowest key in tree
*
* This routine finds the node with lowest key in the tree and returns the
* pointer to the node.
*
* PARAMETERS:
*   tree:    pointer to the root node
*
* RETURNS: the pointer to the node with lowest key in tree
*          (the root if left subtree is empty)
*          NULL if the tree is empty
*/
AvlNode* avlFirstGet (const AvlTree tree);

/*******************************************************************************
* avlLastGet - find a node with highest key in tree
*
* This routine finds the node with highest key in the tree and returns the
* pointer to the node.
*
* PARAMETERS:
*   tree:    pointer to the root node
*
* RETURNS: the pointer to the node with lowest key in the tree
*          (the root if right subtree is empty)
*          NULL if the tree is empty
*/
AvlNode* avlLastGet (const AvlTree tree);

/*******************************************************************************
* avlNextGet - find the next node in tree
*
* This routine finds the next node in the tree of the one that matches <key>.
*
* PARAMETERS:
*   tree:    pointer to the root node
*   key:     sorting key
*   compare: function used to compare sorting keys
*
* RETURNS: the pointer to the next node in tree
*          NULL if next node does not exists
*/
AvlNode* avlNextGet(const AvlTree tree, const void * key, avlCompare compare);

/*******************************************************************************
* avlPrevGet - find the previous node in tree
*
* This routine finds the previous node in the tree of the one that matches <key>.
*
* PARAMETERS:
*   tree:    pointer to the root node
*   key:     sorting key
*   compare: function used to compare sorting keys
*
* RETURNS: the pointer to the previous node in tree
*          NULL if previous node hoes not exists
*/
AvlNode* avlPrevGet(const AvlTree tree, const void * key, avlCompare compare);

/*******************************************************************************
* avlTreeWalk - walk the tree and execute callbacks on each node
*
* This function enters each node in the tree and calls any of the callback
* functions for each node.
*
* This function enters each node in the structure and calls each of the
* callback functions for each node:
*
*  - pre()  callback is called in pre-order
*  - in()   callback is called in in-order
*  - post() callback is called in post-order
*
* The pointers to the callback function can be NULL.
* The walk stops when the callback return a non-zero value
*
* PARAMETERS:
*   tree:    pointer to the root node
*   pre:     callback called in pre-order
*   in:      callback called in in-order
*   post:    callback called in post-order
*   arg:     user provided argument passed to the callbacks
*
* RETURNS: 0 if there are no errors
*          1 if the tree is empty
*          the return code of the callbacks if not zero
*/
int avlTreeWalk(const AvlTree tree, avlCallback pre,
                                    avlCallback in,
                                    avlCallback post,
                                    void* arg);

/*******************************************************************************
* avlTreeSanityCheck - assert correctness of the height fields
*
* This function verifies that height fields are correct throughout the tree.
* This is a debug function, it aborts at the first error in the tree.
*
* PARAMETERS:
*   tree:    pointer to the root node
*
* RETURNS: -1 if there is an error
*           0 otherwise
*/
int avlTreeSanityCheck(const AvlTree tree);

/*******************************************************************************
* avlInsert - insert a node in the tree
*
* This routine inserts a new node in an AVL tree.
* If needed it automatically rebalances the tree, this could replace root.
*
* PARAMETERS:
*   tree:    pointer to the root node
*   node:    node to be added to the tree
*   key:     sorting key
*   compare: function used to compare sorting keys
*
* RETURNS:  0 if there are no errors
*          -1 if there is a generic error
*          -2 if a node with the key exists
*/
int avlInsert(AvlTree *tree, AvlNode* node, void* key, avlCompare compare);

/*******************************************************************************
* avlDelete - delete a node from the tree
*
* This routine removes an existing node in an AVL tree on key basis.
* If needed it automatically rebalances the tree, this could replace root.
*
* PARAMETERS:
*   tree:    pointer to the root node
*   key:     sorting key
*   compare: function used to compare sorting keys
*
* RETURNS: the pointer to the removed node (the caller must delete/free the node)
*          NULL if the node does not exists
*/
AvlNode* avlDelete(AvlTree *tree, void* key, avlCompare compare);

/*******************************************************************************
* avlPrint - graphical print of all tree nodes
*
* This routine prints a graphic of the tree content.
* For the best result, print() should print the node content in a single row.
*
* PARAMETERS:
*   tree:    pointer to the root node
*   print:   function used to print the node
*   arg:     user provided parameter passed to print() callback
*
* RETURNS: none
*/
void avlPrint(const AvlTree tree, avlCallback print, void* arg);

#endif /* AVLTREE_H */

#ifdef __cplusplus
}
#endif
