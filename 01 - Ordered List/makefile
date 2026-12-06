CC = gcc
CFLAGS = -Wall -Wextra

all: meu_programa

meu_programa: main.o orderedlist.o
	$(CC) $(CFLAGS) -o meu_programa main.o orderedlist.o

main.o: main.c orderedlist.h
	$(CC) $(CFLAGS) -c -o main.o main.c

orderedlist.o: orderedlist.c orderedlist.h
	$(CC) $(CFLAGS) -c -o orderedlist.o orderedlist.c

clean:
	rm -f meu_programa main.o orderedlist.o
