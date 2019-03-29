CC=gcc
CFLAGS=-g3

all: avltest

test: all
	valgrind -q --leak-check=yes ./avltest

avltest: avltest.o avltree.o
	$(CC) $(CFLAGS) -o $@ $^

avltest.o avltree.o: avltree.h Makefile

clean:
	$(RM) avltest *.o
