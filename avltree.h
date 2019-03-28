/*
 * avltree.h 
 * From http://www.martinbroadhurst.com/avl-tree-in-c.html
 *
 */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef AVLTREE_H
#define AVLTREE_H
 
#include <stdlib.h>
 
typedef struct avlnode avlnode;
 
struct avlnode
{
    avlnode * left;
    avlnode * right;
    avlnode * parent;
#ifdef IMPROVED_HEIGHT
    unsigned int height;
#else
    unsigned int leftheight;
    unsigned int rightheight;
#endif
    void * data;
};
 
typedef int (*avl_compare)(const void*, const void*);
typedef int (*avl_callback)(void*, void*);
typedef void* (*avl_alloc)(size_t);
typedef void (*avl_free)(void*);
 
struct avltree {
    avlnode * root;
    avl_compare compare;
    avl_alloc alloc;
    avl_free free;
    size_t count;
};
 
typedef struct avltree avltree;
 
struct avlsearchresult
{
    avlnode *node;
    avlnode *parent;
};

typedef struct avlsearchresult avlsearchresult;
 
avltree * avltree_create(avl_compare compare, avl_alloc alloc, avl_free free);
void avltree_delete(avltree * const tree);
int avltree_for_each(const const avltree * tree, avl_callback action, void* arg);
int avltree_walk(const const avltree * tree, avl_callback pre, avl_callback in, avl_callback post, void* arg);
void* avltree_next(const avltree * const tree, const void* data);
void* avltree_prev(const avltree * const tree, const void* data);
void* avltree_max (const avltree * const tree);
void* avltree_min (const avltree * const tree);
void* avltree_add(avltree * const tree, void* data);
void* avltree_find(const avltree * const tree, const void* data);
void* avltree_remove(avltree * const tree, const void* data);
void avltree_empty(avltree * const tree);
size_t avltree_get_count(const avltree * const tree);
void avltree_print(const avltree * const tree, avl_callback print, void* arg);
 
#endif /* AVLTREE_H */

#ifdef __cplusplus
}
#endif

