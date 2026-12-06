CC = gcc
CFLAGS = -Wall -Wextra

.PHONY: all clean

all: meu_programa

meu_programa: main.o binary_tree.o
	$(CC) $(CFLAGS) -o meu_programa main.o binary_tree.o

main.o: main.c binary_tree.h
	$(CC) $(CFLAGS) -c -o main.o main.c

binary_tree.o: binary_tree.c binary_tree.h
	$(CC) $(CFLAGS) -c -o binary_tree.o binary_tree.c

clean:
	rm -f meu_programa main.o binary_tree.o
