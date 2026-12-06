CC = gcc
CFLAGS = -Wall -Wextra

all: meu_programa

meu_programa: main.o queue.o
	$(CC) $(CFLAGS) -o meu_programa main.o queue.o

main.o: main.c queue.h
	$(CC) $(CFLAGS) -c -o main.o main.c

queue.o: queue.c queue.h
	$(CC) $(CFLAGS) -c -o queue.o queue.c

clean:
	rm -f meu_programa main.o queue.o
