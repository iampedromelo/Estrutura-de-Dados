CC = gcc
CFLAGS = -Wall -Wextra

.PHONY: all clean

all: meu_programa

meu_programa: main.o huffman.o
	$(CC) $(CFLAGS) -o meu_programa main.o huffman.o

main.o: main.c huffman.h
	$(CC) $(CFLAGS) -c -o main.o main.c

huffman.o: huffman.c huffman.h
	$(CC) $(CFLAGS) -c -o huffman.o huffman.c

clean:
	rm -f meu_programa main.o huffman.o
