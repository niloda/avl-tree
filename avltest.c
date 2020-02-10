/* avltest.c - AVL tree library */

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

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "avltree.h"

#define NUM_OF_ELEMENTS 32

#define UNUSED_PARAM(p) ((void)(p))

#define STRHELPER(x) #x
#define STRINGIFY(x) STRHELPER(x)

typedef struct test_node
{
  avl_node node;
  char*   string;
} test_node;

static int __print (const avl_node* node, void* arg)
{
  UNUSED_PARAM(arg);
  puts ((((test_node*)node)->string));
  return arg ? *(int*)(arg) : 0;
}

static int __compare (const avl_node* node, const void* key)
{
  return strcmp ( (((test_node*)node)->string), key);
}

int
main(int argc, char **argv)
{
    avl_tree tree = EMPTY_TREE;
    avl_node* result;
    int e;

    char* elements[NUM_OF_ELEMENTS];
    const unsigned int n = sizeof(elements) / sizeof(const char*);


    /* Create random sequence */
    for (e=0; e < n; e++) {
      elements[e] = malloc(16);
      sprintf(elements[e], "%03d", e);
    }

    for (e=0; e < n-1; e++) {
      int idx = (rand() % (n-1-e));
      char* tmp = elements[idx];
      elements[idx] = elements[n-1-e];
      elements[n-1-e] = tmp;
    }

    printf("Unsorted data :\n");
    for (e=0; e < n; e++) {
      printf ("%s ", elements[e]);
    }
    printf ("\n\n");

    printf("avl_insert:\n");
    for (e = 0; e < n; e++) {
    	test_node* node = malloc(sizeof(test_node));

      if (!node)
      {
        fprintf (stderr, "Out of memory al line %d\n", __LINE__);
        exit (1);
      }

      memset (node, 0, sizeof(*node));
      printf("Add: %s\n", elements[e]);
      node->string = elements[e];
      avl_insert(&tree, (avl_node*)node, elements[e], __compare);
//      avl_print (tree, __print, NULL);
      if (avl_sanity_check(tree)) {
          printf("avl_sanity_check: TEST FAILED\n");
          exit(1);
      }
    }

    printf("\navl_sanity_check:\n");
    if (avl_sanity_check(tree)) {
        printf("TEST FAILED\n");
        exit(1);
    }
    else
      printf("TEST passed\n");


    printf("\navl_print:\n");
    avl_print (tree, __print, NULL);
    printf("height %d\n", avl_get_height(tree));

    printf("\navl_walk (pre):\n");
    avl_walk(tree, __print, NULL, NULL, NULL);

    printf("\navl_walk (in):\n");
    avl_walk(tree, NULL, __print, NULL, NULL);

    printf("\navl_walk (post):\n");
    avl_walk(tree, NULL, NULL, __print, NULL);

    printf("\navl_get_next:\n");
    for (e = 0; e < n; e++) {
        result = avl_get_next(tree, elements[e], __compare);
        if (result) {
            printf("Next of %s: %s\n", elements[e], ((test_node*)result)->string);
        }
        else {
            printf("Couldn't find next of %s: TEST %s\n",
                   elements[e],
                   atoi(elements[e]) == (NUM_OF_ELEMENTS-1) ? "passed" : "FAILED");
        }
    }

    printf("\navl_get_next:\n");
    result = avl_get_next(tree, "", __compare);
    if (result) {
        printf("Next of \"\": %s\n", ((test_node*)result)->string);
    }
    else {
        printf("Couldn't find next of \"\": TEST FAILED\n");
    }

    printf("\navl_get_prev:\n");
    for (e = 0; e < n; e++) {
        result = avl_get_prev(tree, elements[e], __compare);
        if (result) {
            printf("Prev of %s: %s\n", elements[e], ((test_node*)result)->string);
        }
        else {
            printf("Couldn't find prev of %s: TEST %s\n",
                   elements[e],
                   !atoi(elements[e]) ? "passed" : "FAILED");
        }
    }

    printf("\navl_get_first:\n");
    result = avl_get_first(tree);
    if (result) {
        printf("  First: %s\n", ((test_node*)result)->string);
    }
    else {
        printf("Couldn't find first node: TEST FAILED\n");
    }

    printf("\navl_get_last:\n");
    result = avl_get_last(tree);
    if (result) {
        printf("  Last: %s:\n", ((test_node*)result)->string);
    }
    else {
        printf("Couldn't find last node: TEST FAILED\n");
    }

    printf("\navl_search:\n");
    for (e = 0; e < n; e++) {
        result = avl_search(tree, elements[e], __compare);
        if (result) {
            printf("Found: %s\n", ((test_node*)result)->string);
        }
        else {
            printf("Couldn't find %s: TEST FAILED\n", elements[e]);
        }
    }
    result = avl_search(tree, STRINGIFY(NUM_OF_ELEMENTS), __compare);
    if (result) {
        printf("Found: %s\n", ((test_node*)result)->string);
    }
    else {
        printf("Couldn't find %s: TEST passed\n", STRINGIFY(NUM_OF_ELEMENTS));
    }

    printf("\navl_delete:\n");
    for (e = 0; e < n; e++) {
       result = avl_delete(&tree, elements[e], __compare);
       if (result) {
           printf("Removed: %s\n", ((test_node*)result)->string);
           free (((test_node*)result)->string);
           free (result);
       }
       else
           printf("Couldn't remove %s: TEST FAILED\n", elements[e]);

//       avl_print (tree, __print, NULL);
       if (avl_sanity_check(tree)) {
           printf("avl_sanity_check: TEST FAILED\n");
           exit(1);
       }
    }

    printf("\navl_sanity_check:\n");
    if (avl_sanity_check(tree))
        printf("TEST FAILED\n");
    else
      printf("TEST passed\n");

    exit (0);
}
