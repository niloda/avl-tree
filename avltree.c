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
* avl_get_height - get the height of a node
*
* This function return the height of a node in the tree.
* If <node> is the root node, the returned value is the height of the tree.
*
* PARAMETERS:
*   node:  pointer to the node
*
* RETURNS: returns the height of the node
*/
int avl_get_height(const avl_node* node)
{
    if(node != EMPTY_TREE) {
        return (node->height);
    } else {
        return (0);
    }
}

/*******************************************************************************
* avl_search - search a specific node in the tree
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
avl_node* avl_search(const avl_tree tree, void* key, avl_compare compare)
{
    avl_node* pNode = tree;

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
* avl_get_first - find a node with lowest key in tree
*
* This function finds the node with lowest key in the tree and returns the
* pointer to the node.
*
* PARAMETERS:
*   tree:    pointer to the root node
*
* RETURNS: the pointer to the node with lowest key in tree
*          (the root if left subtree is empty)
*          NULL if the tree is empty
*/
avl_node* avl_get_first (const avl_tree tree)
{
    avl_node* pNode = NULL;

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
* avl_get_last - find a node with highest key in tree
*
* This function finds the node with highest key in the tree and returns the
* pointer to the node.
*
* PARAMETERS:
*   tree:    pointer to the root node
*
* RETURNS: the pointer to the node with lowest key in the tree
*          (the root if right subtree is empty)
*          NULL if the tree is empty
*/
avl_node* avl_get_last (const avl_tree tree)
{
    avl_node* pNode = NULL;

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
* avl_get_next - find the next node in tree
*
* This function finds the next node in the tree of the one that matches <key>.
*
* PARAMETERS:
*   tree:    pointer to the root node
*   key:     sorting key
*   compare: function used to compare sorting keys
*
* RETURNS: the pointer to the next node in tree
*          NULL if next node does not exists
*/
avl_node* avl_get_next(const avl_tree tree, const void * key, avl_compare compare)
{
    avl_node* pNode = NULL;
    avl_node* pNext = NULL;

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
* avl_get_prev - find the previous node in tree
*
* This function finds the previous node in the tree of the one that matches <key>.
*
* PARAMETERS:
*   tree:    pointer to the root node
*   key:     sorting key
*   compare: function used to compare sorting keys
*
* RETURNS: the pointer to the previous node in tree
*          NULL if previous node hoes not exists
*/
avl_node* avl_get_prev(const avl_tree tree, const void * key, avl_compare compare)
{
    avl_node* pNode = NULL;
    avl_node* pPrev = NULL;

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
* avl_walk - walk the tree and execute callbacks on each node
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
int avl_walk(const avl_tree tree, avl_callback pre,
                                  avl_callback in,
                                  avl_callback post,
                                  void* arg)
{
    int rc = 0;

    if (tree == EMPTY_TREE)
        return (1);

    /* call pre-order function */
    if (NULL != pre)
       if ((rc = pre(tree, arg)))
         return (rc);

    /* walk left side */
    if (tree->left != NULL) {
       if ((rc = avl_walk(tree->left, pre, in, post, arg)))
         return (rc);
    }

    /* call in-order function */
    if (NULL != in)
       if ((rc = in(tree, arg)))
         return (rc);

    /* walk right side */
    if (tree->right != NULL) {
       if ((rc = avl_walk(tree->right, pre, in, post, arg)))
         return (rc);
    }

    /* call post-order function */
    if (NULL != post)
       if ((rc = post(tree, arg)))
         return (rc);
}

/*******************************************************************************
* avl_sanity_check - assert correctness of the height fields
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
int avl_sanity_check(const avl_tree tree)
{
    int rc = 0;

    if(tree != EMPTY_TREE) {
        rc = avl_sanity_check(tree->left);
        if (rc) return rc;

        rc = avl_sanity_check(tree->right);
        if (rc) return rc;

        if ( tree->height !=
             1 + Max(avl_get_height(tree->left), avl_get_height(tree->right)) ) {
          rc = -1;
        }
    }

    return rc;
}

/*******************************************************************************
* avl_fix_height - recompute height of a tree
*
* This function recursively recomputes the height fields of the tree.
*
* PARAMETERS:
*   tree:    pointer to the root node
*
* RETURNS: none
*/
static
void avl_fix_height(avl_tree tree)
{
    assert(tree != EMPTY_TREE);
    tree->height = 1 + Max(avl_get_height(tree->left), avl_get_height(tree->right));
}

/*******************************************************************************
* avl_rotate_right - perform a right rotation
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
void avl_rotate_right(avl_tree *tree)
{
    avl_tree old_root;
    avl_tree new_root;
    avl_tree old_middle;

    old_root = *tree;                                  /* (y) */
    new_root = old_root->left;                         /* (x) */
    old_middle = new_root->right;                      /* (B) */

    old_root->left = old_middle;                       /* (y).right = (B) */
    new_root->right = old_root;                        /* (x).right = (y) */
    *tree = new_root;                                  /* root = (x) */

    /* update heights */
    avl_fix_height((*tree)->right);                    /* old root */
    avl_fix_height(*tree);                             /* new root */
}

/*******************************************************************************
* avl_rotate_left - perform a left rotation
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
void avl_rotate_left(avl_tree *tree)
{
    avl_tree old_root;
    avl_tree new_root;
    avl_tree old_middle;

    old_root = *tree;                                  /* (x) */
    new_root = old_root->right;                        /* (y) */
    old_middle = new_root->left;                       /* (B) */

    old_root->right = old_middle;                      /* (x).right = (B) */
    new_root->left = old_root;                         /* (y).left = (x) */
    *tree = new_root;                                  /* root = (y) */

    /* update heights */
    avl_fix_height((*tree)->left);                     /* old root */
    avl_fix_height(*tree);                             /* new root */
}

/*******************************************************************************
* avl_rebalance - re-balance the tree
*
* This function is called every time a node is added or removed from the tree
* in order to re-balance the tree.
*
* PARAMETERS:
*   tree:    address of the pointer to the root node
*
* RETURNS: none
*/
static
void avl_rebalance(avl_tree *tree)
{
    if(*tree != EMPTY_TREE) {
        avl_fix_height(*tree);
        if(avl_get_height((*tree)->left) > avl_get_height((*tree)->right) + 1) {
             /* imbalanced! */
             /* how to fix it? */
             /* need to look for taller grandchild of left child */
             if(avl_get_height((*tree)->left->left) >
                avl_get_height((*tree)->left->right)) {
                 /* same direction grandchild wins, do single rotation */
                 avl_rotate_right(tree);
                 /* update heights */
             } else {
                 /* opposite direction grandchild moves up, do double rotation */
                 avl_rotate_left(&(*tree)->left);
                 avl_rotate_right(tree);
             }
        } else if(avl_get_height((*tree)->right) > avl_get_height((*tree)->left) + 1) {
            /* imbalanced! */
            /* how to fix it? */
            /* need to look for taller grandchild of right child */
            if(avl_get_height((*tree)->right->right) >
               avl_get_height((*tree)->right->left)) {
                /* same direction grandchild wins, do single rotation */
                avl_rotate_left(tree);
            } else {
                /* opposite direction grandchild moves up, do double rotation */
                avl_rotate_right(&(*tree)->right);
                avl_rotate_left(tree);
            }
        }
        /* update height */
    }
}

/*******************************************************************************
* avl_insert - insert a node in the tree
*
* This function inserts a new node in an AVL tree.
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
int avl_insert(avl_tree *tree, avl_node* node, void* key, avl_compare compare)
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
            rc = avl_insert(&(*tree)->right, node, key, compare);
        } else {
            rc = avl_insert(&(*tree)->left, node, key, compare);
        }

        if (!rc)
            avl_rebalance(tree);
    }

    return (rc);
}

/*******************************************************************************
* avl_find_min - find a node with lowest key in the tree
*
* This function finds the node with lowest key in the tree  and returns the
* pointer to the pointer to the node. Actually returns the pointer to the
* 'left' field of the parent node.
*
* PARAMETERS:
*   tree:    address of the pointer to the root node
*
* RETURNS: the pointer to the pointer the node with lowest key in tree
*          (the root if left subtree is empty)
*/
static avl_node** avl_find_min(avl_tree *tree)
{
    avl_node** pNode = tree;

    assert(tree != EMPTY_TREE);
    assert((*tree) != EMPTY_TREE);

    while ((*pNode)->left) {
        pNode = &(*pNode)->left;
    }

    return (pNode);
}

/*******************************************************************************
* avl_rebalance_up_to_succcessor - recursively re-balance the tree
*
* This function re-balance the tree up to the successor of the root node.
* The successor is always the leftmost node of the right branch
*
* PARAMETERS:
*   tree:    address of the pointer to the root node
*
* RETURNS: none
*/
static
void avl_rebalance_up_to_succcessor(avl_tree *tree)
{
    if((tree != EMPTY_TREE) && ((*tree) != EMPTY_TREE)) {
        avl_rebalance_up_to_succcessor(&((*tree)->left));
        avl_rebalance(tree);
    }
}

/*******************************************************************************
* avl_delete - delete a node from the tree
*
* This function removes an existing node in an AVL tree on key basis.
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
avl_node* avl_delete(avl_tree *tree, void* key, avl_compare compare)
{
    avl_node* pDelete = NULL;

    if((tree == EMPTY_TREE) || (*tree == EMPTY_TREE) || !key || !compare) {
        return (NULL);
    }
    else {
        int rc = compare ((*tree), key);
        if(!rc) {
            /* do we have a right child? */
            if((*tree)->right != EMPTY_TREE) {

                /* Find the successor: min value in right subtree */
                avl_node** ppNode = avl_find_min (&(*tree)->right);
                avl_node* pReplace = (*ppNode);
                pDelete = (*tree);

                /* Replace node with successor */
                *ppNode = pReplace->right;
                pReplace->right = (*tree)->right;
                pReplace->left = (*tree)->left;
                pReplace->height = (*tree)->height;
                *tree = pReplace;

                /* re-balance tree up to the successor */
                avl_rebalance_up_to_succcessor (&((*tree)->right));

            } else {
                /* splice out root */
                pDelete = (*tree);
                *tree = (*tree)->left;
            }
        } else if (rc < 0) {
            pDelete = avl_delete(&(*tree)->right, key, compare);
        } else {
            pDelete = avl_delete(&(*tree)->left, key, compare);
        }
    }

    /* re-balance the tree */
    avl_rebalance(tree);

    return (pDelete);
}

/*******************************************************************************
* avl_print_leading_string - print leading strings of the graph
*
* This function prints leading strings up to the current nested level of the graph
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
void avl_print_leading_string (const llist *p)
{
    if (p) {
        avl_print_leading_string(p->prev);
        printf("%s", p->str);
    }
}

/*******************************************************************************
* avl_print_recursive - graphical print of all tree nodes
*
* This function recursively prints a graphic of the tree content.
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
void avl_print_recursive(avl_tree tree, avl_callback print, void* arg, llist * prev, int isLeft)
{
    llist currEntry = { prev, "    " };
    char *prev_str = currEntry.str;

    if (tree == EMPTY_TREE)
        return;

    avl_print_recursive (tree->right, print, arg, &currEntry, 1);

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

    avl_print_leading_string (&currEntry);
    printf ("h=%d ", tree->height);
    print(tree, arg);

    if (prev) prev->str = prev_str;
    currEntry.str = "   |";

    avl_print_recursive (tree->left, print, arg, &currEntry, 0);
    if (!prev) puts("");
}

/*******************************************************************************
* avl_print - graphical print of all tree nodes
*
* This function prints a graphic of the tree content.
* For the best result, print() should print the node content in a single row.
*
* PARAMETERS:
*   tree:    pointer to the root node
*   print:   function used to print the node
*   arg:     user provided parameter passed to print() callback
*
* RETURNS: none
*/
void avl_print(const avl_tree tree, avl_callback print, void* arg)
{
    if ((tree != EMPTY_TREE) && (print != NULL)) {
        avl_print_recursive (tree, print, arg, NULL, 0);
    }
}
