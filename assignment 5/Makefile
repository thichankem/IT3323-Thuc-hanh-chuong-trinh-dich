CFLAGS = -Wall
CC = gcc

all: parser main

main: main.o parser.o scanner.o reader.o charcode.o token.o error.o symtab.o debug.o semantics.o
	$(CC) $(CFLAGS) $^ -o $@

parser: main
	cp main parser

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o *~ main parser
