#include <stdio.h>
#include <stdlib.h>
#include "fila.h"

Fila *fila_criar(int capacidade) {
    Fila *f = malloc(sizeof(Fila));
    if (!f) { perror("malloc"); exit(EXIT_FAILURE); }
    f->dados = malloc(capacidade * sizeof(int));
    if (!f->dados) { perror("malloc"); exit(EXIT_FAILURE); }
    f->inicio = 0;
    f->tamanho = 0;
    f->capacidade = capacidade;
    return f;
}

bool fila_enfileirar(Fila *f, int valor) {
    if (fila_cheia(f)) return false;
    int fim = (f->inicio + f->tamanho) % f->capacidade;
    f->dados[fim] = valor;
    f->tamanho++;
    return true;
}

bool fila_desenfileirar(Fila *f, int *saida) {
    if (fila_vazia(f)) return false;
    *saida = f->dados[f->inicio];
    f->inicio = (f->inicio + 1) % f->capacidade;
    f->tamanho--;
    return true;
}

bool fila_vazia(const Fila *f) { return f->tamanho == 0; }
bool fila_cheia(const Fila *f) { return f->tamanho == f->capacidade; }

void fila_destruir(Fila *f) {
    free(f->dados);
    free(f);
}
