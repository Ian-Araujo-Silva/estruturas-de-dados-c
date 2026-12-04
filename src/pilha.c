#include <stdio.h>
#include <stdlib.h>
#include "pilha.h"

Pilha *pilha_criar(void) {
    Pilha *p = malloc(sizeof(Pilha));
    if (!p) { perror("malloc"); exit(EXIT_FAILURE); }
    p->capacidade = 4;
    p->topo = 0;
    p->dados = malloc(p->capacidade * sizeof(int));
    if (!p->dados) { perror("malloc"); exit(EXIT_FAILURE); }
    return p;
}

void pilha_empilhar(Pilha *p, int valor) {
    if (p->topo == p->capacidade) {
        int nova = p->capacidade * 2;
        int *dados = realloc(p->dados, nova * sizeof(int));
        if (!dados) { perror("realloc"); exit(EXIT_FAILURE); }
        p->dados = dados;
        p->capacidade = nova;
    }
    p->dados[p->topo++] = valor;
}

bool pilha_desempilhar(Pilha *p, int *saida) {
    if (pilha_vazia(p)) return false;
    *saida = p->dados[--p->topo];
    return true;
}

bool pilha_topo(const Pilha *p, int *saida) {
    if (pilha_vazia(p)) return false;
    *saida = p->dados[p->topo - 1];
    return true;
}

bool pilha_vazia(const Pilha *p) { return p->topo == 0; }

void pilha_destruir(Pilha *p) {
    free(p->dados);
    free(p);
}
