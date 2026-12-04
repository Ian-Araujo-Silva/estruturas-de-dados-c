#ifndef PILHA_H
#define PILHA_H
#include <stdbool.h>

/* Pilha (LIFO) com vetor dinâmico que dobra de capacidade quando enche. */
typedef struct {
    int *dados;
    int topo;
    int capacidade;
} Pilha;

Pilha *pilha_criar(void);
void pilha_empilhar(Pilha *p, int valor);
bool pilha_desempilhar(Pilha *p, int *saida);
bool pilha_topo(const Pilha *p, int *saida);
bool pilha_vazia(const Pilha *p);
void pilha_destruir(Pilha *p);

#endif
