CC=gcc
CFLAGS=-g3
LIBTOOL=ar

LIB=libavl.a
LIB_OBJS=avltree.o
OBJS=avltest.o avltree.o

all: avltest

test: all
	valgrind -q --leak-check=yes ./avltest

lib: $(LIB)

$(LIB): all
	$(LIBTOOL) cr $@ $(LIB_OBJS)
	ranlib $@

avltest: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJS): avltree.h Makefile

clean:
	$(RM) avltest *.o
