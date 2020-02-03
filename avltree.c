/* avltree.c - AVL tree library */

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

/*
 * avltree.c
 *
 * An AVL tree (named after inventors Adelson-Velsky and Landis)
 * is a self-balanced binary search tree in which the heights of the
 * two child subtrees of any node differ by at most one. At any time
 * they are not allowed to differ by more than one.
 *
 * Looking at the below schemas, the first tree is balanced, while the
 * other two are unbalanced since the difference between the left and
 * right sub-trees of node A is of 2:
 *
 *                   A                          C
 *                    \                        /
 *      B              B                      B
 *     / \              \                    /
 *    A   C              C                  A
 *
 *   Balanced      Not Balanced          Not Balanced
 *                 "Right too high"      "Left too high"
 *
 * When a tree becomes unbalanced after a insertion or deletion operation,
 * the balance can be restored by rotations, which change the shape of
 * the tree,
 *
 * Below are a left rotation at A node, and a right rotation at C node:
 *
 *      A   <--+                         +-->  C
 *       \     |                         |    /
 *        B  -+  -->      B             +-  B    -->     B
 *         \             / \               /            / \
 *          C           A   C             A            A   C
 *
 *           Left Rotation                 Right Rotation
 *
 * If unbalanced trees cannot be balanced by a single rotation, we need to
 * do a double rotation:
 *
 *  - A double left rotation is a left rotation on the left sub-tree
 *    followed by a right rotation on the root
 *  - A double right rotation is a right rotation on the right sub-tree
 *    followed by a left rotation on the root
 *
 * For example, here is a double left rotation:
 *
 *      C                +-->   C
 *     /                 |    /
 *    A  <--+    -->     +-  B      -->      B
 *     \    |               /               / \
 *      B  -+              A               A   C
 *
 * 1. Rotate Left at A   2. Rotate Right at C
 *
 * and here is a double right rotation:
 *
 *      A                 A  <--+
 *       \                 \    |
 *  +-->  C     -->         B  -+    -->     B
 *  |    /                   \              / \
 *  +-  B                     C            A   C
 *
 * 1. Rotate Right at C   2. Rotate Left at A
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "avltree.h"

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
int avlTreeHeightGet(const AvlNode* node)
{
    if(node != EMPTY_TREE) {
        return (node->height);
    } else {
        return (0);
    }
}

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
AvlNode* avlSearch(const AvlTree tree, void* key, avlCompare compare)
{
    AvlNode* pNode = tree;

    if(tree == EMPTY_TREE || !key || !compare) {
        return (NULL);
    }

    while (pNode)
    {
        int rc = compare (pNode, key);
        if(!rc) {
            return (pNode);
        } else if (rc < 0){
            pNode = pNode->right;
        } else {
            pNode = pNode->left;
        }
    }

    return (NULL);
}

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
AvlNode* avlFirstGet (const AvlTree tree)
{
    AvlNode* pNode = NULL;

    if (tree == EMPTY_TREE)
        return (NULL);

    pNode = tree;

    while (pNode->left != NULL)
    {
        pNode = pNode->left;
    }

    return (pNode);
}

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
AvlNode* avlLastGet (const AvlTree tree)
{
    AvlNode* pNode = NULL;

    if (tree == EMPTY_TREE)
        return (NULL);

    pNode = tree;

    while (pNode->right != NULL)
    {
        pNode = pNode->right;
    }

    return (pNode);
}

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
AvlNode* avlNextGet(const AvlTree tree, const void * key, avlCompare compare)
{
    AvlNode* pNode = NULL;
    AvlNode* pNext = NULL;

    if ((tree == EMPTY_TREE) || !key || !compare)
        return (NULL);

    pNode = tree;

    while (NULL != pNode) {
        if (compare (pNode, key) <= 0)
            pNode = pNode->right;
        else {
            pNext = pNode;
            pNode = pNode->left;
        }
    }
    return (pNext);
}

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
AvlNode* avlPrevGet(const AvlTree tree, const void * key, avlCompare compare)
{
    AvlNode* pNode = NULL;
    AvlNode* pPrev = NULL;

    if ((tree == EMPTY_TREE) || !key)
        return (NULL);

    pNode = tree;

    while (NULL != pNode) {
        if (compare (pNode, key) >= 0)
            pNode = pNode->left;
         else {
            pPrev = pNode;
            pNode = pNode->right;
        }
    }
    return (pPrev);
}

/*******************************************************************************
* avlTreeWalk - walk the tree and execute callbacks on each node
*
* This function enters each node in the tree and calls any of the callback
* functions for each node.
*
*  - pre()  callback is called in pre-order
*  - in()   callback is called in in-order
*  - post() callback is called in post-order
*
* The pointers to the callback function can be NULL.
* The walk stops when a callback return a non-zero value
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
                                    void* arg)
{
    int rc = 0;

    if (tree == EMPTY_TREE)
        return (1);

    /* call pre-order routine */
    if (NULL != pre)
       if ((rc = pre(tree, arg)))
         return (rc);

    /* walk left side */
    if (tree->left != NULL) {
       if ((rc = avlTreeWalk(tree->left, pre, in, post, arg)))
         return (rc);
    }

    /* call in-order routine */
    if (NULL != in)
       if ((rc = in(tree, arg)))
         return (rc);

    /* walk right side */
    if (tree->right != NULL) {
       if ((rc = avlTreeWalk(tree->right, pre, in, post, arg)))
         return (rc);
    }

    /* call post-order routine */
    if (NULL != post)
       if ((rc = post(tree, arg)))
         return (rc);
}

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
int avlTreeSanityCheck(const AvlTree tree)
{
    int rc = 0;

    if(tree != EMPTY_TREE) {
        rc = avlTreeSanityCheck(tree->left);
        if (rc) return rc;

        rc = avlTreeSanityCheck(tree->right);
        if (rc) return rc;

        if ( tree->height !=
             1 + Max(avlTreeHeightGet(tree->left), avlTreeHeightGet(tree->right)) ) {
          rc = -1;
        }
    }

    return rc;
}

/*******************************************************************************
* avlFixHeight - recompute height of a tree
*
* This function recursively recomputes the height fields of the tree.
*
* PARAMETERS:
*   tree:    pointer to the root node
*
* RETURNS: none
*/
static
void avlFixHeight(AvlTree tree)
{
    assert(tree != EMPTY_TREE);
    tree->height = 1 + Max(avlTreeHeightGet(tree->left), avlTreeHeightGet(tree->right));
}

/*******************************************************************************
* avlRotateRight - perform a right rotation
*
* This function performs a right rotation of the left child to root:
*
*       y     Rotate right     x
*      / \        --->        / \
*     x   C                  A   y
*    / \                        / \
*   A   B                      B   C
*
* PARAMETERS:
*   tree:    address of the pointer to the root node
*
* RETURNS: none
*/
static
void avlRotateRight(AvlTree *tree)
{
    AvlTree oldRoot;
    AvlTree newRoot;
    AvlTree oldMiddle;

    oldRoot = *tree;                                  /* (y) */
    newRoot = oldRoot->left;                          /* (x) */
    oldMiddle = newRoot->right;                       /* (B) */

    oldRoot->left = oldMiddle;                        /* (y).right = (B) */
    newRoot->right = oldRoot;                         /* (x).right = (y) */
    *tree = newRoot;                                  /* root = (x) */

    /* update heights */
    avlFixHeight((*tree)->right);                     /* old root */
    avlFixHeight(*tree);                              /* new root */
}

/*******************************************************************************
* avlRotateLeft - perform a left rotation
*
* This function performs a left rotation of the right child to root
*
*       y     Rotate left      x
*      / \        <---        / \
*     x   C                  A   y
*    / \                        / \
*   A   B                      B   C
*
* PARAMETERS:
*   tree:    address of the pointer to the root node
*
* RETURNS: none
*/
static
void avlRotateLeft(AvlTree *tree)
{
    AvlTree oldRoot;
    AvlTree newRoot;
    AvlTree oldMiddle;

    oldRoot = *tree;                                  /* (x) */
    newRoot = oldRoot->right;                         /* (y) */
    oldMiddle = newRoot->left;                        /* (B) */

    oldRoot->right = oldMiddle;                       /* (x).right = (B) */
    newRoot->left = oldRoot;                          /* (y).left = (x) */
    *tree = newRoot;                                  /* root = (y) */

    /* update heights */
    avlFixHeight((*tree)->left);                      /* old root */
    avlFixHeight(*tree);                              /* new root */
}

/*******************************************************************************
* avlRebalance - re-balance the tree
*
* This routine is called every time a node is added or removed from the tree
* in order to re-balance the tree.
*
* PARAMETERS:
*   tree:    address of the pointer to the root node
*
* RETURNS: none
*/
static
void avlRebalance(AvlTree *tree)
{
    if(*tree != EMPTY_TREE) {
        avlFixHeight(*tree);
        if(avlTreeHeightGet((*tree)->left) > avlTreeHeightGet((*tree)->right) + 1) {
             /* imbalanced! */
             /* how to fix it? */
             /* need to look for taller grandchild of left child */
             if(avlTreeHeightGet((*tree)->left->left) >
                avlTreeHeightGet((*tree)->left->right)) {
                 /* same direction grandchild wins, do single rotation */
                 avlRotateRight(tree);
                 /* update heights */
             } else {
                 /* opposite direction grandchild moves up, do double rotation */
                 avlRotateLeft(&(*tree)->left);
                 avlRotateRight(tree);
             }
        } else if(avlTreeHeightGet((*tree)->right) > avlTreeHeightGet((*tree)->left) + 1) {
            /* imbalanced! */
            /* how to fix it? */
            /* need to look for taller grandchild of right child */
            if(avlTreeHeightGet((*tree)->right->right) >
               avlTreeHeightGet((*tree)->right->left)) {
                /* same direction grandchild wins, do single rotation */
                avlRotateLeft(tree);
            } else {
                /* opposite direction grandchild moves up, do double rotation */
                avlRotateRight(&(*tree)->right);
                avlRotateLeft(tree);
            }
        }
        /* update height */
    }
}

/*******************************************************************************
* avlInsert - insert a node in the tree
*
* This routine inserts a new node in an AVL tree.
* If needed it automatically rebalances the tree, this could replace root.
*
* PARAMETERS:
*   tree:    address of the pointer to the root node
*   node:    node to be added to the tree
*   key:     sorting key
*   compare: function used to compare sorting keys
*
* RETURNS:  0 if there are no errors
*          -1 if there is a generic error
*          -2 if a node with the key exists
*/
int avlInsert(AvlTree *tree, AvlNode* node, void* key, avlCompare compare)
{
    int rc = 0;

    if ((tree == EMPTY_TREE) || (tree == EMPTY_TREE) || !node || !key || !compare)
        return (-1);

    /* insertion procedure */
    if(*tree == EMPTY_TREE) {
        node->left = EMPTY_TREE;
        node->right = EMPTY_TREE;
        node->height = 1;
        (*tree) = node;
        return (rc);
    }
    else {
        rc = compare ((*tree), key);
        if(!rc) {
            return (-2);  /* duplicated key error */
        } else if (rc < 0){
            rc = avlInsert(&(*tree)->right, node, key, compare);
        } else {
            rc = avlInsert(&(*tree)->left, node, key, compare);
        }

        if (!rc)
            avlRebalance(tree);
    }

    return (rc);
}

/*******************************************************************************
* avlFindMin - find a node with lowest key in the tree
*
* This routine finds the node with lowest key in the tree  and returns the
* pointer to the pointer to the node. Actually returns the pointer to the
* 'left' field of the parent node.
*
* PARAMETERS:
*   tree:    address of the pointer to the root node
*
* RETURNS: the pointer to the pointer the node with lowest key in tree
*          (the root if left subtree is empty)
*/
static AvlNode** avlFindMin(AvlTree *tree)
{
    AvlNode** pNode = tree;

    assert(tree != EMPTY_TREE);
    assert((*tree) != EMPTY_TREE);

    while ((*pNode)->left) {
        pNode = &(*pNode)->left;
    }

    return (pNode);
}

/*******************************************************************************
* avlRebalanceUpToSucccessor - recursively re-balance the tree
*
* This routine re-balance the tree up to the successor of the root node.
* The successor is always the leftmost node of the right branch
*
* PARAMETERS:
*   tree:    address of the pointer to the root node
*
* RETURNS: none
*/
static
void avlRebalanceUpToSucccessor(AvlTree *tree)
{
    if((tree != EMPTY_TREE) && ((*tree) != EMPTY_TREE)) {
        avlRebalanceUpToSucccessor(&((*tree)->left));
        avlRebalance(tree);
    }
}

/*******************************************************************************
* avlDelete - delete a node from the tree
*
* This routine removes an existing node in an AVL tree on key basis.
* If needed it automatically rebalances the tree, this could replace root.
*
* The caller has in charge the de-allocation of the removed node.
*
* PARAMETERS:
*   tree:    address of the pointer to the root node
*   key:     sorting key
*   compare: function used to compare sorting keys
*
* RETURNS: the pointer to the removed node (the caller must delete/free the node)
*          NULL if the node does not exists
*/
AvlNode* avlDelete(AvlTree *tree, void* key, avlCompare compare)
{
    AvlNode* pDelete = NULL;

    if((tree == EMPTY_TREE) || (*tree == EMPTY_TREE) || !key || !compare) {
        return (NULL);
    }
    else {
        int rc = compare ((*tree), key);
        if(!rc) {
            /* do we have a right child? */
            if((*tree)->right != EMPTY_TREE) {

                /* Find the successor: min value in right subtree */
                AvlNode** ppNode = avlFindMin (&(*tree)->right);
                AvlNode* pReplace = (*ppNode);
                pDelete = (*tree);

                /* Replace node with successor */
                *ppNode = pReplace->right;
                pReplace->right = (*tree)->right;
                pReplace->left = (*tree)->left;
                pReplace->height = (*tree)->height;
                *tree = pReplace;

                /* re-balance tree up to the successor */
                avlRebalanceUpToSucccessor (&((*tree)->right));

            } else {
                /* splice out root */
                pDelete = (*tree);
                *tree = (*tree)->left;
            }
        } else if (rc < 0) {
            pDelete = avlDelete(&(*tree)->right, key, compare);
        } else {
            pDelete = avlDelete(&(*tree)->left, key, compare);
        }
    }

    /* re-balance the tree */
    avlRebalance(tree);

    return (pDelete);
}

/*******************************************************************************
* avlPrintLeadingString - print leading strings of the graph
*
* This routine prints leading strings up to the current nested level of the graph
*
* PARAMETERS:
*   trunk:   pointer to the list of string to print
*
* RETURNS: none
*/
typedef struct leading_list llist;
struct leading_list {
    llist *prev;
    char * str;
};

static
void avlPrintLeadingString (const llist *p)
{
    if (p) {
        avlPrintLeadingString(p->prev);
        printf("%s", p->str);
    }
}

/*******************************************************************************
* avlPrintRecursive - graphical print of all tree nodes
*
* This routine recursively prints a graphic of the tree content.
*
* PARAMETERS:
*   tree:    pointer to the root node
*   print:   function used to print the node
*   arg:     user provided parameter passed to print() callback
*   prev:    list of string (one for each height layer) to print
*   isLeft:  print of the left subtree
*
* RETURNS: none
*/
static
void avlPrintRecursive(AvlTree tree, avlCallback print, void* arg, llist * prev, int isLeft)
{
    llist currEntry = { prev, "    " };
    char *prev_str = currEntry.str;

    if (tree == EMPTY_TREE)
        return;

    avlPrintRecursive (tree->right, print, arg, &currEntry, 1);

    if (!prev)
        currEntry.str = "---";
    else if (isLeft) {
        if (prev) prev->str = "   +";          /* branch above */
        currEntry.str = "---";
        prev_str = "   |";
    } else {
        prev->str = prev ? "   +" : prev_str;  /* branch below */
        currEntry.str = "---";
    }

    avlPrintLeadingString (&currEntry);
    printf ("h=%d ", tree->height);
    print(tree, arg);

    if (prev) prev->str = prev_str;
    currEntry.str = "   |";

    avlPrintRecursive (tree->left, print, arg, &currEntry, 0);
    if (!prev) puts("");
}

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
void avlPrint(const AvlTree tree, avlCallback print, void* arg)
{
    if ((tree != EMPTY_TREE) && (print != NULL)) {
        avlPrintRecursive (tree, print, arg, NULL, 0);
    }
}
