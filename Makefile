CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude
SRC = src/lista.c src/pilha.c src/fila.c src/arvore.c

all: demo

demo: $(SRC) src/main.c
	$(CC) $(CFLAGS) $^ -o demo

test: $(SRC) tests/testes.c
	$(CC) $(CFLAGS) $^ -o testes && ./testes

clean:
	rm -f demo testes demo.exe testes.exe

.PHONY: all test clean
