CC=gcc
CFLAGS=-g3
LIBTOOL=ar

LIB=libavl.a
OBJS=avltest.o avltree.o

all: avltest

test: all
	valgrind -q --leak-check=yes ./avltest

lib: $(LIB)

$(LIB): all
	$(LIBTOOL) cr $@ $(OBJS)
	ranlib $@

avltest: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJS): avltree.h Makefile

clean:
	$(RM) avltest *.o
