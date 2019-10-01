/*
 * avltree.c
 * (from: from: http://www.cs.yale.edu/homes/aspnes/pinewiki/C(2f)AvlTree.html)
 *
 *
 * An AVL tree is a height-balanced binary search tree in which the heights
 * of a node’s two sub-trees are not allowed to differ by more than one.
 * For example, the first tree below is balanced, while the other two are
 * unbalanced because they are "heavy" on one side or the other:
 *
 *                   A                          C
 *                    \                        /
 *      B              B                      B
 *     / \               \                   /
 *    A   C               C                 A
 *
 *   Balanced      Not Balanced          Not Balanced
 *                 "Right Heavy"         "Left Heavy"
 *
 * If a tree becomes unbalanced by an addition or deletion, the balance can
 * be restored by rotations, which change the shape of the tree, but preserve
 * the BST property. Below are a left rotation at A, and a right rotation at C:
 *
 *        A                                    C
 *         \                                  /
 *           B      -->      B               B      -->      B
 *            \             / \            /                / \
 *             C           A   C          A                A   C
 *
 *            Left Rotation                     Right Rotation
 *
 * Some unbalanced trees cannot be balanced by a single rotation.
 * For example, the two trees below are simply converted into each other by a
 * single rotation of the top node:
 *
 *    C         -->        A
 *   /      Rotate Right    \
 *  B                        C
 *   \         <--          /
 *     A    Rotate Left    B
 *
 * In this case we need to do a double rotation:
 *
 *    A double left rotation is a left rotation on the left subtree
 *    followed by a right rotation on the root
 *    A double right rotation is a right rotation on the right subtree
 *    followed by a left rotation on the root
 *
 * For example, here is a double left rotation:
 *
 *    C               C
 *   /               /
 *  A      -->      B      -->      B
 *   \             /               / \
 *    B           A               A   C
 *
 * 1. Rotate Left at A   2. Rotate Right at C
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "avltree.h"

/* implementation of an AVL tree with explicit heights */

/* return height of an AVL tree */
int
avlTreeHeightGet(const AvlTree tree)
{
    if(tree != AVL_EMPTY) {
        return tree->height;
    } else {
        return 0;
    }
}

/* return  pointer to the node whose key matches <key>, NULL otherwise */
AvlNode*
avlSearch(const AvlTree tree, void* key, avlCompare compare)
{
    AvlNode* pNode = tree;

    if(tree == AVL_EMPTY || !key || !compare) {
        return NULL;
    }

    while (pNode)
    {
        int rc = compare (pNode, key);
        if(!rc) {
            return pNode;
        } else if (rc < 0){
            pNode = pNode->child[RIGHT_CHILD];
        } else {
            pNode = pNode->child[LEFT_CHILD];
        }
    }

    return NULL;
}

/* Return a pointer to the node with lowest key */
/* in tree ordering */
AvlNode* avlFirstGet (const AvlTree tree)
{
    AvlNode* pNode = NULL;

    if (tree == AVL_EMPTY)
        return NULL;

    pNode = tree;

    while (pNode->child[LEFT_CHILD] != NULL)
    {
        pNode = pNode->child[LEFT_CHILD];
    }

    return (pNode);
}

/* Return a pointer to the node with highest key */
/* in tree ordering */
AvlNode* avlLastGet (const AvlTree tree)
{
    AvlNode* pNode = NULL;

    if (tree == AVL_EMPTY)
        return NULL;

    pNode = tree;

    while (pNode->child[RIGHT_CHILD] != NULL)
    {
        pNode = pNode->child[RIGHT_CHILD];
    }

    return (pNode);
}

/* Return a successor in tree ordering */
AvlNode* avlNextGet(const AvlTree tree, const void * key, avlCompare compare)
{
    AvlNode* pNode = NULL;
    AvlNode* pNext = NULL;

    if ((tree == AVL_EMPTY) || !key || !compare)
        return NULL;

    pNode = tree;

    while (NULL != pNode) {
        if (compare (pNode, key) <= 0)
            pNode = pNode->child[RIGHT_CHILD];
        else {
            pNext = pNode;
            pNode = pNode->child[LEFT_CHILD];
        }
    }
    return pNext;
}

/* Return a predecessor in tree ordering */
AvlNode* avlPrevGet(const AvlTree tree, const void * key, avlCompare compare)
{
    AvlNode* pNode = NULL;
    AvlNode* pPrev = NULL;

    if ((tree == AVL_EMPTY) || !key)
        return NULL;

    pNode = tree;

    while (NULL != pNode) {
        if (compare (pNode, key) >= 0)
            pNode = pNode->child[LEFT_CHILD];
         else {
            pPrev = pNode;
            pNode = pNode->child[RIGHT_CHILD];
        }
    }
    return pPrev;
}

/* Walk the tree and call pre-order, in-order and post-order */
/* callbacks accordingly */
/* The walk stops when the callback return a non-zero value  */
int avlTreeWalk(const AvlTree tree, avlCallback pre,
                                    avlCallback in,
                                    avlCallback post,
                                    void* arg)
{
    int rc = 0;

    if (tree == AVL_EMPTY)
        return 1;

    /* call pre-order routine */
    if (NULL != pre)
       if ((rc = pre(tree, arg)))
         return rc;

    /* walk left side */
    if (tree->child[LEFT_CHILD] != NULL) {
       if ((rc = avlTreeWalk(tree->child[LEFT_CHILD], pre, in, post, arg)))
         return rc;
    }

    /* call in-order routine */
    if (NULL != in)
       if ((rc = in(tree, arg)))
         return rc;

    /* walk right side */
    if (tree->child[RIGHT_CHILD] != NULL) {
       if ((rc = avlTreeWalk(tree->child[RIGHT_CHILD], pre, in, post, arg)))
         return rc;
    }

    /* call post-order routine */
    if (NULL != post)
       if ((rc = post(tree, arg)))
         return rc;
}

#define Max(x,y) ((x)>(y) ? (x) : (y))

/* assert height fields are correct throughout tree */
void
avlTreeSanityCheck(const AvlTree root)
{
    int i;

    if(root != AVL_EMPTY) {
        for(i = 0; i < 2; i++) {
            avlTreeSanityCheck(root->child[i]);
        }

        assert(root->height == 1 + Max(avlTreeHeightGet(root->child[LEFT_CHILD]), avlTreeHeightGet(root->child[RIGHT_CHILD])));
    }
}

/* recompute height of a node */
static void
avlFixHeight(AvlTree tree)
{
    assert(tree != AVL_EMPTY);

    tree->height = 1 + Max(avlTreeHeightGet(tree->child[LEFT_CHILD]), avlTreeHeightGet(tree->child[RIGHT_CHILD]));
}

/* rotate child[d] to root */
/* assumes child[d] exists */
/* Picture:
 *
 *     y     Rotate right     x
 *    / \        --->        / \
 *   x   C                  A   y
 *  / \          <---          / \
 * A   B     Rotate left      B   C
 *
 */

static void
avlRotateRigh(AvlTree *root)
{
    AvlTree oldRoot;
    AvlTree newRoot;
    AvlTree oldMiddle;

    oldRoot = *root;
    newRoot = oldRoot->child[LEFT_CHILD];
    oldMiddle = newRoot->child[RIGHT_CHILD];

    oldRoot->child[LEFT_CHILD] = oldMiddle;
    newRoot->child[RIGHT_CHILD] = oldRoot;
    *root = newRoot;

    /* update heights */
    avlFixHeight((*root)->child[RIGHT_CHILD]);   /* old root */
    avlFixHeight(*root);                /* new root */
}

static void
avlRotateLeft(AvlTree *root)
{
    AvlTree oldRoot;
    AvlTree newRoot;
    AvlTree oldMiddle;

    oldRoot = *root;
    newRoot = oldRoot->child[RIGHT_CHILD];
    oldMiddle = newRoot->child[LEFT_CHILD];

    oldRoot->child[RIGHT_CHILD] = oldMiddle;
    newRoot->child[LEFT_CHILD] = oldRoot;
    *root = newRoot;

    /* update heights */
    avlFixHeight((*root)->child[LEFT_CHILD]);   /* old root */
    avlFixHeight(*root);                /* new root */
}


/* re-balance at node if necessary */
/* also fixes height */
static void
avlRebalance(AvlTree *tree)
{
    if(*tree != AVL_EMPTY) {
        if(avlTreeHeightGet((*tree)->child[LEFT_CHILD]) > avlTreeHeightGet((*tree)->child[RIGHT_CHILD]) + 1) {
             /* imbalanced! */
             /* how to fix it? */
             /* need to look for taller grandchild of child[d] */
             if(avlTreeHeightGet((*tree)->child[LEFT_CHILD]->child[LEFT_CHILD]) >
                avlTreeHeightGet((*tree)->child[LEFT_CHILD]->child[RIGHT_CHILD])) {
                 /* same direction grandchild wins, do single rotation */
                 avlRotateRigh(tree);
             } else {
                 /* opposite direction grandchild moves up, do double rotation */
                 avlRotateLeft(&(*tree)->child[LEFT_CHILD]);
                 avlRotateRigh(tree);
             }
        }
        else if(avlTreeHeightGet((*tree)->child[RIGHT_CHILD]) > avlTreeHeightGet((*tree)->child[LEFT_CHILD]) + 1) {
            /* imbalanced! */
            /* how to fix it? */
            /* need to look for taller grandchild of child[d] */
            if(avlTreeHeightGet((*tree)->child[RIGHT_CHILD]->child[RIGHT_CHILD]) >
               avlTreeHeightGet((*tree)->child[RIGHT_CHILD]->child[LEFT_CHILD])) {
                /* same direction grandchild wins, do single rotation */
                avlRotateLeft(tree);
            } else {
                /* opposite direction grandchild moves up, do double rotation */
                avlRotateRigh(&(*tree)->child[RIGHT_CHILD]);
                avlRotateLeft(tree);
            }
        }
        else
        /* update height */
        avlFixHeight(*tree);
    }
}

/* insert into tree */
/* this may replace root, which is why we pass */
/* in a AvlTree */
/* return non-zero on error */
int
avlInsert(AvlTree *tree, AvlNode* node, void* key, avlCompare compare)
{
    int rc = 0;

    if ((tree == AVL_EMPTY) || !node || !key || !compare)
        return -1;

    /* insertion procedure */
    if(*tree == AVL_EMPTY) {
        node->child[LEFT_CHILD] = AVL_EMPTY;
        node->child[RIGHT_CHILD] = AVL_EMPTY;
        node->height = 1;
        (*tree) = node;
        return rc;
    }
    else {
        rc = compare ((*tree), key);
        if(!rc) {
            return -1;  // error
        } else if (rc < 0){
            rc = avlInsert(&(*tree)->child[RIGHT_CHILD], node, key, compare);
        } else {
            rc = avlInsert(&(*tree)->child[LEFT_CHILD], node, key, compare);
        }

        if (!rc)
            avlRebalance(tree);
    }

    return rc;
}

#if 0
/* print all elements of the tree in order */
void
avlPrintKeys(AvlTree tree)
{
    if(tree != AVL_EMPTY) {
        avlPrintKeys(tree->child[LEFT_CHILD]);
        printf("%d\n", tree->key);
        avlPrintKeys(tree->child[RIGHT_CHILD]);
    }
}
#endif

static AvlNode** avlFindMin(AvlTree *tree)
{
    AvlNode** Node = tree;

    assert((*tree) != AVL_EMPTY);

    while ((*Node)->child[LEFT_CHILD]) {
        Node = &(*Node)->child[LEFT_CHILD];
    }

    return Node;
}

/* delete the given value */
AvlNode*
avlDelete(AvlTree *tree, void* key, avlCompare compare)
{
    AvlNode* pDelete = NULL;

    if((*tree == AVL_EMPTY) || !key || !compare) {
        return NULL;
    }
    else {
        int rc = compare ((*tree), key);
        if(!rc) {
            /* do we have a right child? */
            if((*tree)->child[RIGHT_CHILD] != AVL_EMPTY) {
                /* Find the successor: min value in right subtree */
                AvlNode** ppReplace = avlFindMin (&(*tree)->child[RIGHT_CHILD]);
                AvlNode* pReplace = (*ppReplace);
                pDelete = (*tree);

                /* Replace node with successor */
                *ppReplace = pReplace->child[RIGHT_CHILD];
                pReplace->child[RIGHT_CHILD] = (*tree)->child[RIGHT_CHILD];
                pReplace->child[LEFT_CHILD] = (*tree)->child[LEFT_CHILD];
                pReplace->height = (*tree)->height;
                *tree = pReplace;

            } else {
                /* splice out root */
                pDelete = (*tree);
                *tree = (*tree)->child[LEFT_CHILD];
            }
        } else if (rc < 0) {
            pDelete = avlDelete(&(*tree)->child[RIGHT_CHILD], key, compare);
        } else {
            pDelete = avlDelete(&(*tree)->child[LEFT_CHILD], key, compare);
        }
    }

    /* re-balance the tree */
    avlRebalance(tree);

    return pDelete;
}

typedef struct trunk trunk;
struct trunk {
    trunk *prev;
    char * str;
};

static void
avlPrintTrunk (const trunk *p)
{
    if (p) {
        avlPrintTrunk(p->prev);
        printf("%s", p->str);
    }
}

static void
avlPrintRecursive(AvlTree tree, avlCallback print, void* arg, trunk * prev, int is_left)
{
    trunk thisDisplay = { prev, "    " };
    char *prev_str = thisDisplay.str;

    if (tree == AVL_EMPTY)
        return;

    avlPrintRecursive (tree->child[RIGHT_CHILD], print, arg, &thisDisplay, 1);

    if (!prev)
        thisDisplay.str = "---";
    else if (is_left) {
        thisDisplay.str = ".--";
        prev_str = "   |";
    } else {
        thisDisplay.str = "`--";
        prev->str = prev_str;
    }

    avlPrintTrunk (&thisDisplay);
    printf ("h=%d ", tree->height);
    print(tree, arg);

    if (prev) prev->str = prev_str;
    thisDisplay.str = "   |";

    avlPrintRecursive (tree->child[LEFT_CHILD], print, arg, &thisDisplay, 0);
    if (!prev) puts("");
}

void
avlPrint(const AvlTree tree, avlCallback print, void* arg)
{
    if ((tree != AVL_EMPTY) && (print != NULL)) {
        avlPrintRecursive (tree, print, arg, NULL, 0);
    }
}

