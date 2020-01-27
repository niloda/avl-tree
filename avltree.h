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

#define AVL_EMPTY (0)

/* implementation of an AVL tree with explicit heights */
typedef struct avlNode {
    struct avlNode *left;
    struct avlNode *right;
    int height;
} AvlNode;

typedef int (*avlCompare)(const AvlNode*, const void*);
typedef int (*avlCallback)(const AvlNode*, void*);
 
/* return the height of a tree */
int avlTreeHeightGet(const AvlTree tree);

/* return  pointer to the node whose key matches <key>, NULL otherwise */
AvlNode* avlSearch(AvlTree tree, void* key, avlCompare compare);

/* Return a pointer to the node with lowest key */
/* (according to the avlCompare callback) */
AvlNode* avlFirstGet (const AvlTree tree);

/* Return a pointer to the node with highest key */
/* (according to the avlCompare callback) */
AvlNode* avlLastGet (const AvlTree tree);

/* Return a successor in tree ordering */
AvlNode* avlNextGet(const AvlTree tree, const void * key, avlCompare compare);

/* Return a predecessor in tree ordering */
AvlNode* avlPrevGet(const AvlTree tree, const void * key, avlCompare compare);

/* Walk the tree and call pre-order, in-order and post-order */
/* callbacks accordingly */
/* The walk stops when the callback return a non-zero value  */
int avlTreeWalk(const AvlTree tree, avlCallback pre,
                                    avlCallback in,
                                    avlCallback post,
                                    void* arg);

/* insert a new element into a tree */
/* note *tree is actual tree */
/* return non-zero on error*/
int avlInsert(AvlTree *tree, AvlNode* node, void* key, avlCompare compare);

/* run sanity checks on tree (for debugging) */
/* assert will fail if heights are wrong */
void avlTreeSanityCheck(const AvlTree tree);

/* delete the node with key*/
AvlNode*
avlDelete(AvlTree *tree, void* key, avlCompare compare);

/* graphical print of all tree nodes in order */
void
avlPrint(const AvlTree tree, avlCallback print, void* arg);

#endif /* AVLTREE_H */

#ifdef __cplusplus
}
#endif
