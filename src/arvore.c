#include <stdio.h>
#include <stdlib.h>
#include "arvore.h"

NoArvore *arvore_inserir(NoArvore *raiz, int valor) {
    if (!raiz) {
        NoArvore *no = malloc(sizeof(NoArvore));
        if (!no) { perror("malloc"); exit(EXIT_FAILURE); }
        no->valor = valor;
        no->esq = no->dir = NULL;
        return no;
    }
    if (valor < raiz->valor) raiz->esq = arvore_inserir(raiz->esq, valor);
    else if (valor > raiz->valor) raiz->dir = arvore_inserir(raiz->dir, valor);
    return raiz;
}

static NoArvore *menor(NoArvore *raiz) {
    while (raiz->esq) raiz = raiz->esq;
    return raiz;
}

NoArvore *arvore_remover(NoArvore *raiz, int valor) {
    if (!raiz) return NULL;
    if (valor < raiz->valor) {
        raiz->esq = arvore_remover(raiz->esq, valor);
    } else if (valor > raiz->valor) {
        raiz->dir = arvore_remover(raiz->dir, valor);
    } else {
        if (!raiz->esq || !raiz->dir) {
            NoArvore *filho = raiz->esq ? raiz->esq : raiz->dir;
            free(raiz);
            return filho;
        }
        NoArvore *sucessor = menor(raiz->dir);
        raiz->valor = sucessor->valor;
        raiz->dir = arvore_remover(raiz->dir, sucessor->valor);
    }
    return raiz;
}

bool arvore_buscar(const NoArvore *raiz, int valor) {
    while (raiz) {
        if (valor == raiz->valor) return true;
        raiz = valor < raiz->valor ? raiz->esq : raiz->dir;
    }
    return false;
}

int arvore_altura(const NoArvore *raiz) {
    if (!raiz) return 0;
    int e = arvore_altura(raiz->esq), d = arvore_altura(raiz->dir);
    return 1 + (e > d ? e : d);
}

int arvore_em_ordem(const NoArvore *raiz, int *saida, int pos) {
    if (!raiz) return pos;
    pos = arvore_em_ordem(raiz->esq, saida, pos);
    saida[pos++] = raiz->valor;
    return arvore_em_ordem(raiz->dir, saida, pos);
}

void arvore_destruir(NoArvore *raiz) {
    if (!raiz) return;
    arvore_destruir(raiz->esq);
    arvore_destruir(raiz->dir);
    free(raiz);
}
