# Makefile for 'hashtable' module
#
# David Kotz, April 2016, 2017, 2019, 2021
# updated by Xia Zhou, July 2016, 2018, January 2019
# Claire Chang

OBJS = hashtabletest.o hashtable.o hash.o ../lib/file.o ../lib/mem.o ../set/set.o
LIBS =

CFLAGS = -Wall -pedantic -std=c11 -ggdb -I../lib -I../set
CC = gcc
MAKE = make
# for memory-leak tests
VALGRIND = valgrind --leak-check=full --show-leak-kinds=all

hashtabletest: $(OBJS)
	$(CC) $(CFLAGS) $^ $(LIBS) -o $@

hashtabletest.o: hashtable.h ../lib/file.h ../set/set.o
hashtable.o: hashtable.h
hash.o: hash.h
../lib/file.o: ../lib/file.h
../set/set.o: ../set/set.h

.PHONY: test clean

test: hashtabletest
	./hashtabletest

clean:
	rm -rf *.dSYM  # MacOS debugger info
	rm -f *~ *.o
	rm -f hashtabletest
	rm -f core
