/*
 * avltree.c 
 * From http://www.martinbroadhurst.com/avl-tree-in-c.html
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
 */

#include <stdio.h>
#include <stdlib.h>
#include <avltree.h>

#ifndef max 
#define max(a,b) (((a) > (b)) ? (a) : (b))
#endif

#ifndef min
#define min(a,b) (((a) < (b)) ? (a) : (b))
#endif
 
#ifdef IMPROVED_HEIGHT
#define avlnode_get_max_height(node) ((node)->height)
#endif

avltree * avltree_create(avl_compare compare, avl_alloc alloc, avl_free free)
{
    if (!compare || !alloc || !free)
        return NULL;

    avltree * const tree = alloc(sizeof(avltree));
    if (tree != NULL) {
        tree->root = NULL;
        tree->compare = compare;
        tree->alloc = alloc;
        tree->free = free;
        tree->count = 0;
    }
    return tree;
}
 
static void avlnode_delete(const avltree * tree, avlnode *node)
{
    tree->free(node);
}
 
static void avltree_empty_recursive(const avltree * tree, avlnode * root)
{
    if (root->left) {
        avltree_empty_recursive(tree, root->left);
    }
    if (root->right) {
        avltree_empty_recursive(tree, root->right);
    }
    avlnode_delete(tree, root);
}
 
void avltree_empty(avltree * const tree)
{
    if (tree && tree->root) {
        avltree_empty_recursive(tree, tree->root);
        tree->root = NULL;
        tree->count = 0;
    }
}
 
void avltree_delete(avltree * const tree)
{
    if (tree) {
        avltree_empty(tree);
        tree->free(tree);
    }
}
 
static int avltree_for_each_recursive(const avlnode * root, avl_callback action, void* arg)
{
    int rc = 0;

    if (root->left != NULL) {
        rc = avltree_for_each_recursive(root->left, action, arg);
        if (rc) return rc;
    }

    rc = action(root->data, arg);
    if (rc) return rc;

    if (root->right != NULL) {
        rc = avltree_for_each_recursive(root->right, action, arg);
        if (rc) return rc;
    }
}
 
int avltree_for_each(const avltree * tree, avl_callback action, void* arg)
{
    if (tree && &tree->root && action) {
         return avltree_for_each_recursive(tree->root, action, arg);
    }
}

static int avltree_walk_recursive(const avlnode * const root, avl_callback pre,
                                                              avl_callback in,
                                                              avl_callback post,
                                                              void* arg)
{
    int rc = 0;

    /* call pre-order routine */
    if (NULL != pre)
       if ((rc = pre(root->data, arg)))
         return rc;

    /* walk left side */
    if (root->left != NULL) {
       if ((rc = avltree_walk_recursive(root->left, pre, in, post, arg)))
         return rc;
    }

    /* call in-order routine */
    if (NULL != in)
       if ((rc = in(root->data, arg)))
         return rc;

    /* walk right side */
    if (root->right != NULL) {
       if ((rc = avltree_walk_recursive(root->right, pre, in, post, arg)))
         return rc;
    }

    /* call post-order routine */
    if (NULL != post)
       if ((rc = post(root->data, arg)))
         return rc;
}

int avltree_walk(const avltree * tree, avl_callback pre,
                                       avl_callback in,
                                       avl_callback post,
                                       void* arg)
{
    /* FIXME: at least one of 'pre', 'in' and 'post' must not be NULL */
    if (tree && tree->root) {
        return avltree_walk_recursive(tree->root, pre, in, post, arg);
    }
} 

void* avltree_next(const avltree * const tree, const void * data)
{
    avlnode* node = NULL;
    avlnode* next = NULL;

    if (!tree || !data)
        return NULL;

    node = tree->root;

    while (NULL != node) {
        if (tree->compare (node->data, data) <= 0)
            node = node->right;
        else
        {
            next = node;
            node = node->left; 
        } 
    }
    return next ? next->data : NULL;
}

void* avltree_prev(const avltree * const tree, const void * data)
{
    avlnode* node = NULL;
    avlnode* prev = NULL;

    if (!tree || !data)
        return NULL;

    node = tree->root;

    while (NULL != node) {
        if (tree->compare (node->data, data) >= 0)
            node = node->left;
        else
        {
            prev = node;
            node = node->right; 
        } 
    }
    return prev ? prev->data : NULL;
}

static int avltree_search(const avltree * const tree, avlsearchresult *result, const void * data)
{
    int found = 0;

    result->node = tree->root;

    while (!found && result->node != NULL) {
        int rv = tree->compare(result->node->data, data);
        if (rv == 0) {
            found = 1;
        }
        else {
            result->parent = result->node;
            if (rv > 0) {
                result->node = result->node->left;
            }
            else if (rv < 0) {
                result->node = result->node->right;
            }
        }
    }
    return found;
}
 
static avlnode * avlnode_create(avltree * const tree, const void * data)
{
    avlnode * node = tree->alloc(sizeof(avlnode));
    if (node) {
        node->left = NULL;
        node->right = NULL;
        node->parent = NULL;
#ifdef IMPROVED_HEIGHT
        node->height = 0;
#else
        node->leftheight = 0;
        node->rightheight = 0;
#endif
        node->data = (void*)data;
    }
    return node;
}
 
#ifndef IMPROVED_HEIGHT   /* Macro is used */
static int avlnode_get_max_height(const avlnode *node)
{
    int height;
    if (node->leftheight > node->rightheight) {
        height = node->leftheight;
    }
    else {
        height = node->rightheight;
    }
    return height;
}
#endif
 
static void avlnode_fix_height(avlnode *node)
{
#ifdef IMPROVED_HEIGHT
    node->height = 0;
    if (node->left) {
        node->height = avlnode_get_max_height(node->left) + 1;
    }
    if (node->right) {
        node->height = max (node->height, avlnode_get_max_height(node->right) + 1);
    }
#else
    node->leftheight = 0;
    node->rightheight = 0;
    if (node->left) {
        node->leftheight = avlnode_get_max_height(node->left) + 1;
    }
    if (node->right) {
        node->rightheight = avlnode_get_max_height(node->right) + 1;
    }
#endif
}
 
static void avltree_rotate_left(avltree * const tree, avlnode *node)
{
    avlnode *right = node->right;
    if (node == tree->root) {
        tree->root = right;
    }
    else if (node == node->parent->left) {
        node->parent->left = right;
    }
    else {
        node->parent->right = right;
    }
    right->parent = node->parent;
    if (right->left) {
        node->right = right->left;
        node->right->parent = node;
    }
    else {
        node->right = NULL;
    }
    right->left = node;
    node->parent = right;
    avlnode_fix_height(node);
    avlnode_fix_height(right);
}
 
static void avltree_rotate_right(avltree * const tree, avlnode *node)
{
    avlnode *left = node->left;
    if (node == tree->root) {
        tree->root = left;
    }
    else if (node == node->parent->left) {
        node->parent->left = left;
    }
    else {
        node->parent->right = left;
    }
    left->parent = node->parent;
    if (left->right) {
        node->left = left->right;
        node->left->parent = node;
    }
    else {
        node->left = NULL;
    }
    left->right = node;
    node->parent = left;
    avlnode_fix_height(node);
    avlnode_fix_height(left);
}
 
static int avlnode_get_balance_factor(const avlnode * const node)
{
#ifdef IMPROVED_HEIGHT
    int height = 0;

    if (node->left) {
        height = avlnode_get_max_height(node->left) + 1;
    }
    if (node->right) {
        height -= avlnode_get_max_height(node->right) + 1;
    }
    return height;
#else
    return node->leftheight - node->rightheight;
#endif
}
 
static void avltree_rebalance(avltree * const tree, avlnode *node)
{
    avlnode *current = node;
    while (current != NULL) {
        avlnode *parent = current->parent;
        int balance;
        avlnode_fix_height(current);
        balance = avlnode_get_balance_factor(current);
        if (balance <= -2) {
            /* Right heavy */
            const int rightbalance = avlnode_get_balance_factor(current->right);
            if (rightbalance < 0) {
                avltree_rotate_left(tree, current);
            }
            else {
                avltree_rotate_right(tree, current->right);
                avltree_rotate_left(tree, current);
            }
        }
        else if (balance >= 2) {
            /* Left heavy */
            const int leftbalance = avlnode_get_balance_factor(current->left);
            if (leftbalance > 0) {
                avltree_rotate_right(tree, current);
            }
            else {
                avltree_rotate_left(tree, current->left);
                avltree_rotate_right(tree, current);
            }
        }
        current = parent;
    }
}
 
void* avltree_min (const avltree * const tree)
{
    avlnode* node = NULL;

    if (!tree || !tree->root)
        return NULL;

    node = tree->root;

    while (node->left != NULL)
    {
        node = node->left;
    }

    return (node->data);
}

void* avltree_max (const avltree * const tree)
{
    avlnode* node = NULL;

    if (!tree || !tree->root)
        return NULL;

    node = tree->root;

    while (node->right != NULL)
    {
        node = node->right;
    }

    return (node->data);
}

void* avltree_add(avltree * const tree, void * const data)
{
    void *temp = NULL;
    avlsearchresult result;
    result.node = NULL;
    result.parent = NULL;

    if (!tree || !data)
        return NULL;
 
    if (avltree_search(tree, &result, data)) {
        temp = result.node->data;
        result.node->data = data;
    }
    else {
        avlnode *node = avlnode_create(tree, data);
        if (result.node == tree->root) {
            tree->root = node;
        }
        else {
            int rv = tree->compare(data, result.parent->data);
            if (rv < 0) {
                result.parent->left = node;
            }
            else {
                result.parent->right = node;
            }
            node->parent = result.parent;
            avltree_rebalance(tree, node);
        }
        tree->count++;
    }
     
    return temp;
}
 
void* avltree_find(const avltree * const tree, const void * data)
{
    void *temp = NULL;
    avlsearchresult result;
    result.node = NULL;
    result.parent = NULL;
 
    if (!tree || !data)
        return NULL;
 
    if (avltree_search(tree, &result, data)) {
        temp = result.node->data;
    }
    return temp;
}
 
static avlnode *avlnode_find_min(avlnode *node)
{
    avlnode *current = node;
 
    while (current->left) {
        current = current->left;
    }
    return current;
}
 
static void avltree_remove_node(avltree * const tree, avlnode *node)
{
    if (node->left && node->right) {
        /* Node with 2 children */
        avlnode *successor = avlnode_find_min(node->right);
        node->data = successor->data;
        avltree_remove_node(tree, successor);
    }
    else {
        avlnode *parent = node->parent;
        if (node->left) {
            /* Node with only left child */
            if (node->parent) {
                if (node == node->parent->left) {
                    node->parent->left = node->left;
                    node->parent->left->parent = node->parent;
                }
                else {
                    node->parent->right = node->left;
                    node->parent->right->parent = node->parent;
                }
            }
            else {
                tree->root = node->left;
                tree->root->parent = NULL;
            }
        }
        else if (node->right) {
            /* Node with only right child */
            if (node->parent) {
                if (node == node->parent->left) {
                    node->parent->left = node->right;
                    node->parent->left->parent = node->parent;
                }
                else {
                    node->parent->right = node->right;
                    node->parent->right->parent = node->parent;
                }
            }
            else {
                tree->root = node->right;
                tree->root->parent = NULL;
            }
        }
        else {
            /* Node with no children */
            if (node->parent) {
                if (node == node->parent->left) {
                    node->parent->left = NULL;
                }
                else {
                    node->parent->right = NULL;
                }
            }
            else {
                tree->root = NULL;
            }
        }
        avlnode_delete(tree, node);
        avltree_rebalance(tree, parent);
        tree->count--;
    }
}
 
void* avltree_remove(avltree * const tree, const void * data)
{
    void *temp = NULL;
    avlsearchresult result;
    result.node = NULL;
    result.parent = NULL;
 
    if (!tree || !data)
        return NULL;
 
    if (avltree_search(tree, &result, data)) {
        temp = result.node->data;
        avltree_remove_node(tree, result.node);
    }
    return temp;
}
 
size_t avltree_get_count(const avltree * const tree)
{
    return tree->count;
}

/* --- */

typedef struct trunk trunk;
struct trunk {
    trunk *prev;
    char * str;
};
 
static void avltree_print_trunk (trunk *p)
{
    if (p) {
        avltree_print_trunk(p->prev);
        printf("%s", p->str);
    }
}

void avltree_print_recursive(const avlnode * const root, avl_callback print, void* arg, trunk * prev, int is_left)
{
    trunk this_disp = { prev, "    " };
    char *prev_str = this_disp.str;

    if (!root) return;

    avltree_print_recursive (root->right, print, arg, &this_disp, 1);
 
    if (!prev)
        this_disp.str = "---";
    else if (is_left) {
        this_disp.str = ".--";
        prev_str = "   |";
    } else {
        this_disp.str = "`--";
        prev->str = prev_str;
    }
 
    avltree_print_trunk (&this_disp);
#ifdef IMPROVED_HEIGHT
    printf ("h=%d ", root->height); 
#else
    printf ("h=%d ", max(root->leftheight, root->rightheight)); 
#endif
    print(root->data, arg);
 
    if (prev) prev->str = prev_str;
    this_disp.str = "   |";
 
    avltree_print_recursive (root->left, print, arg, &this_disp, 0);
    if (!prev) puts("");
}

void avltree_print(const avltree * const tree, avl_callback print, void* arg)
{
    if (tree && print) {
        avltree_print_recursive (tree->root, print, arg, NULL, 0);
    }
}

