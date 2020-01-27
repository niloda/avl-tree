# Makefile - for building AVL tree library
#
#   Copyright 2020 Danilo Pala
#
#   Licensed under the Apache License, Version 2.0 (the "License");
#   you may not use this file except in compliance with the License.
#   You may obtain a copy of the License at
#
#       http://www.apache.org/licenses/LICENSE-2.0
#
#   Unless required by applicable law or agreed to in writing, software
#   distributed under the License is distributed on an "AS IS" BASIS,
#   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
#   See the License for the specific language governing permissions and
#   limitations under the License
#
#   change history
#   --------------------------
#   2019-03-31   First release
#
#   DESCRIPTION
#   This file contains the makefile rules for building the AVL tree library
#   and test code
#

CC       = gcc
CFLAGS   = -g3
LIBTOOL  = ar

LIB      = libavl.a
LIB_OBJS = avltree.o
OBJS     = avltest.o avltree.o
TEST     = avltest

all: $(TEST) $(LIB)

test: all
	valgrind -q --leak-check=yes ./avltest

lib: $(LIB)

$(LIB): $(OBJS)
	$(LIBTOOL) cr $@ $(LIB_OBJS)
	ranlib $@

$(TEST): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJS): avltree.h Makefile

clean:
	$(RM) $(TEST) $(OBJS) $(LIB)
