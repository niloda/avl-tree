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

typedef struct TestNode
{
  AvlNode node;
  char*   string;
} TestNode;

static int __print (const AvlNode* node, void* arg)
{
  UNUSED_PARAM(arg);
  puts ((((TestNode*)node)->string));
  return arg ? *(int*)(arg) : 0;
}

static int __compare (const AvlNode* node, const void* key)
{
  return strcmp ( (((TestNode*)node)->string), key);
}

int
main(int argc, char **argv)
{
    AvlTree tree = EMPTY_TREE;
    AvlNode* result;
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

    printf("avlInsert:\n");
    for (e = 0; e < n; e++) {
    	TestNode* node = malloc(sizeof(TestNode));

      if (!node)
      {
        fprintf (stderr, "Out of memory al line %d\n", __LINE__);
        exit (1);
      }

      memset (node, 0, sizeof(*node));
      printf("Add: %s\n", elements[e]);
      node->string = elements[e];
      avlInsert(&tree, (AvlNode*)node, elements[e], __compare);
//      avlPrint (tree, __print, NULL);
      if (avlTreeSanityCheck(tree)) {
          printf("avlTreeSanityCheck: TEST FAILED\n");
          exit(1);
      }
    }

    printf("\navlTreeSanityCheck:\n");
    if (avlTreeSanityCheck(tree)) {
        printf("TEST FAILED\n");
        exit(1);
    }
    else
      printf("TEST passed\n");


    printf("\navlPrint:\n");
    avlPrint (tree, __print, NULL);
    printf("height %d\n", avlTreeHeightGet(tree));

    printf("\navlTreeWalk (pre):\n");
    avlTreeWalk(tree, __print, NULL, NULL, NULL);

    printf("\navlTreeWalk (in):\n");
    avlTreeWalk(tree, NULL, __print, NULL, NULL);

    printf("\navlTreeWalk (post):\n");
    avlTreeWalk(tree, NULL, NULL, __print, NULL);

    printf("\navlNextGet:\n");
    for (e = 0; e < n; e++) {
        result = avlNextGet(tree, elements[e], __compare);
        if (result) {
            printf("Next of %s: %s\n", elements[e], ((TestNode*)result)->string);
        }
        else {
            printf("Couldn't find next of %s: TEST %s\n",
                   elements[e],
                   atoi(elements[e]) == (NUM_OF_ELEMENTS-1) ? "passed" : "FAILED");
        }
    }

    printf("\navlNextGet:\n");
    result = avlNextGet(tree, "", __compare);
    if (result) {
        printf("Next of \"\": %s\n", ((TestNode*)result)->string);
    }
    else {
        printf("Couldn't find next of \"\": TEST FAILED\n");
    }

    printf("\navlPrevGet:\n");
    for (e = 0; e < n; e++) {
        result = avlPrevGet(tree, elements[e], __compare);
        if (result) {
            printf("Prev of %s: %s\n", elements[e], ((TestNode*)result)->string);
        }
        else {
            printf("Couldn't find prev of %s: TEST %s\n",
                   elements[e],
                   !atoi(elements[e]) ? "passed" : "FAILED");
        }
    }

    printf("\navlFirstGet:\n");
    result = avlFirstGet(tree);
    if (result) {
        printf("  First: %s\n", ((TestNode*)result)->string);
    }
    else {
        printf("Couldn't find first node: TEST FAILED\n");
    }

    printf("\navlLastGet:\n");
    result = avlLastGet(tree);
    if (result) {
        printf("  Last: %s:\n", ((TestNode*)result)->string);
    }
    else {
        printf("Couldn't find last node: TEST FAILED\n");
    }

    printf("\navlSearch:\n");
    for (e = 0; e < n; e++) {
        result = avlSearch(tree, elements[e], __compare);
        if (result) {
            printf("Found: %s\n", ((TestNode*)result)->string);
        }
        else {
            printf("Couldn't find %s: TEST FAILED\n", elements[e]);
        }
    }
    result = avlSearch(tree, STRINGIFY(NUM_OF_ELEMENTS), __compare);
    if (result) {
        printf("Found: %s\n", ((TestNode*)result)->string);
    }
    else {
        printf("Couldn't find %s: TEST passed\n", STRINGIFY(NUM_OF_ELEMENTS));
    }

    printf("\navlDelete:\n");
    for (e = 0; e < n; e++) {
       result = avlDelete(&tree, elements[e], __compare);
       if (result) {
           printf("Removed: %s\n", ((TestNode*)result)->string);
           free (((TestNode*)result)->string);
           free (result);
       }
       else
           printf("Couldn't remove %s: TEST FAILED\n", elements[e]);

//       avlPrint (tree, __print, NULL);
       if (avlTreeSanityCheck(tree)) {
           printf("avlTreeSanityCheck: TEST FAILED\n");
           exit(1);
       }
    }

    printf("\navlTreeSanityCheck:\n");
    if (avlTreeSanityCheck(tree))
        printf("TEST FAILED\n");
    else
      printf("TEST passed\n");

    exit (0);
}
