#ifndef ARVORE_H
#define ARVORE_H
#include <stdbool.h>

/* Árvore binária de busca (sem valores repetidos). */
typedef struct NoArvore {
    int valor;
    struct NoArvore *esq, *dir;
} NoArvore;

NoArvore *arvore_inserir(NoArvore *raiz, int valor);
NoArvore *arvore_remover(NoArvore *raiz, int valor);
bool arvore_buscar(const NoArvore *raiz, int valor);
int arvore_altura(const NoArvore *raiz);
int arvore_em_ordem(const NoArvore *raiz, int *saida, int pos);
void arvore_destruir(NoArvore *raiz);

#endif
