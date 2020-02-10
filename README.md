# AVL tree library
## Overview

This project provides a library to manage a balanced tree using AVL algorithm.
The library implements the basic operations to insert and remove nodes from the tree and to simplify data navigation. The nodes in the tree are sorted using a user-defined function for comparing node's key. There cannot be two (or more) nodes in the tree with the same key. A balancing algorithm is run after adding or removing a node.

Naming convention is snake case.

The data structure of the node is user-definded and based on the extension of the avl_node type, that must be the first field in the node structure.

For example:

    typedef struct my_node
    {
        avl_node node;
        int      number;
        char*    string;
    } my_node;

In such a way, a pointer to myNode can be cast to a pointer to avl_node.

A simple test program is provided with the library which generates an unsorted sequence of strings corresponding to the numbers from 000 to 031 and inserts it in a sorted tree. All methods provided by the library are then run based on the contents of the resulting tree. Having chosen the strings corresponding to a sequence of numbers, it is quite easy to understand from the printouts if the methods return the expected data, for example, one cannot be wrong in checking the previous and subsequent numbers.

## Author

  Danilo Pala

## License

  Licensed under the Apache License, Version 2.0 (the "License");
  you may not use this file except in compliance with the License.
  You may obtain a copy of the License at

   http://www.apache.org/licenses/LICENSE-2.0

  Unless required by applicable law or agreed to in writing, software
  distributed under the License is distributed on an "AS IS" BASIS,
  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  See the License for the specific language governing permissions and
  limitations under the License

## Library Reference

The following methods have been implemented:

> avl_insert
> ___
> This routine inserts a new node in an AVL tree.
> If needed it automatically rebalances the tree, this could replace root.

  ___int avl_insert(avl_tree *tree, avl_node* node, void* key, avl_compare compare);___

> avl_delete
> ___
> This routine removes an existing node in an AVL tree on key basis.
> If needed it automatically rebalances the tree, this could replace root.
> The caller has in charge the de-allocation of the removed node.

  ___avl_node* avl_delete(avl_tree *tree, void* key, avl_compare compare);___

> avl_search
> ___
> This function looks in the tree for the node that matches <key>.

  ___avl_node* avl_search(avl_tree tree, void* key, avl_compare compare);___

> avl_get_first
> ___
> This routine finds the node with lowest key in the tree and returns the

  ___avl_node* avl_get_first (const avl_tree tree);___

> avl_get_last
> ___
> This routine finds the node with highest key in the tree and returns the
> pointer to the node.

  ___avl_node* avl_get_last (const avl_tree tree);___

> avl_get_next
> ___
> This routine finds the next node in the tree of the one that matches <key>.

  ___avl_node* avl_get_next(const avl_tree tree, const void * key, avl_compare compare);___

> avl_get_prev
> ___
> This routine finds the previous node in the tree of the one that matches <key>.

  ___avl_node* avl_get_prev(const avl_tree tree, const void * key, avl_compare compare);___

> avl_get_height
> ___
> This function return the height of a node in the tree. If node is the root node,
> the returned value is the height of the tree.

  ___int avl_get_height(const avl_node* node);___

> avl_sanity_check
> ___
> This function verifies that height fields are correct throughout the tree.
> This is a debug function, it aborts at the first error in the tree.

 ___int avl_sanity_check(const avl_tree tree);___

> avl_walk
> ___
> This function enters each node in the tree and calls any of the callback
> functions for each node.
> The walk stops when a callback return a non-zero value

 ___int avl_walk(const avl_tree tree, avl_callback pre, avl_callback in, avl_callback post, void* arg);___


> avl_print
> ___
> This routine prints a graphic of the tree content.
> For the best result, print() should print the node content in a single row.

  ___void avl_print(const avl_tree tree, avl_callback print, void* arg);___

## Include files

  avltree.h

## How to build the Library
To build the library libavl.a enter the folowing command:

    $ make lib

## How to run the test

To run the test enter the following command:

    $ make test

*valgrind* is used in order to check for memory leak, if you don't have valgrind you can enter the following two commands:

    $ make
    $ ./avltest
