#include <stdio.h>
#include <stdlib.h>
#include "lista.h"

static NoLista *novo_no(int valor) {
    NoLista *no = malloc(sizeof(NoLista));
    if (!no) { perror("malloc"); exit(EXIT_FAILURE); }
    no->valor = valor;
    no->prox = NULL;
    return no;
}

Lista *lista_criar(void) {
    Lista *l = malloc(sizeof(Lista));
    if (!l) { perror("malloc"); exit(EXIT_FAILURE); }
    l->inicio = NULL;
    l->tamanho = 0;
    return l;
}

void lista_inserir_inicio(Lista *l, int valor) {
    NoLista *no = novo_no(valor);
    no->prox = l->inicio;
    l->inicio = no;
    l->tamanho++;
}

void lista_inserir_fim(Lista *l, int valor) {
    NoLista *no = novo_no(valor);
    if (!l->inicio) {
        l->inicio = no;
    } else {
        NoLista *atual = l->inicio;
        while (atual->prox) atual = atual->prox;
        atual->prox = no;
    }
    l->tamanho++;
}

bool lista_remover(Lista *l, int valor) {
    NoLista **ptr = &l->inicio;
    while (*ptr) {
        if ((*ptr)->valor == valor) {
            NoLista *alvo = *ptr;
            *ptr = alvo->prox;
            free(alvo);
            l->tamanho--;
            return true;
        }
        ptr = &(*ptr)->prox;
    }
    return false;
}

bool lista_contem(const Lista *l, int valor) {
    for (NoLista *n = l->inicio; n; n = n->prox)
        if (n->valor == valor) return true;
    return false;
}

void lista_inverter(Lista *l) {
    NoLista *anterior = NULL, *atual = l->inicio;
    while (atual) {
        NoLista *prox = atual->prox;
        atual->prox = anterior;
        anterior = atual;
        atual = prox;
    }
    l->inicio = anterior;
}

void lista_imprimir(const Lista *l) {
    printf("[");
    for (NoLista *n = l->inicio; n; n = n->prox)
        printf("%d%s", n->valor, n->prox ? " -> " : "");
    printf("]\n");
}

void lista_destruir(Lista *l) {
    NoLista *n = l->inicio;
    while (n) {
        NoLista *prox = n->prox;
        free(n);
        n = prox;
    }
    free(l);
}
