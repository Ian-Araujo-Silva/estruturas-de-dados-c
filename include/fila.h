#ifndef FILA_H
#define FILA_H
#include <stdbool.h>

/* Fila (FIFO) circular de capacidade fixa. */
typedef struct {
    int *dados;
    int inicio;
    int tamanho;
    int capacidade;
} Fila;

Fila *fila_criar(int capacidade);
bool fila_enfileirar(Fila *f, int valor);
bool fila_desenfileirar(Fila *f, int *saida);
bool fila_vazia(const Fila *f);
bool fila_cheia(const Fila *f);
void fila_destruir(Fila *f);

#endif
