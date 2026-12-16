CFLAGS = -Wall
CC = gcc

all: kplc

kplc: main.o parser.o scanner.o reader.o charcode.o token.o error.o symtab.o debug.o semantics.o instructions.o codegen.o
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o *~ kplc
