#include <stdio.h>
#include "lista.h"
#include "pilha.h"
#include "fila.h"
#include "arvore.h"

static int falhas = 0, total = 0;
#define CHECAR(cond) do { total++; if (!(cond)) { falhas++; \
    printf("FALHOU: %s (linha %d)\n", #cond, __LINE__); } } while (0)

static void testar_lista(void) {
    Lista *l = lista_criar();
    lista_inserir_fim(l, 2);
    lista_inserir_inicio(l, 1);
    lista_inserir_fim(l, 3);
    CHECAR(l->tamanho == 3);
    CHECAR(l->inicio->valor == 1);
    CHECAR(lista_contem(l, 3));
    CHECAR(lista_remover(l, 2));
    CHECAR(!lista_remover(l, 99));
    lista_inverter(l);
    CHECAR(l->inicio->valor == 3 && l->inicio->prox->valor == 1);
    lista_destruir(l);
}

static void testar_pilha(void) {
    Pilha *p = pilha_criar();
    int v;
    CHECAR(!pilha_desempilhar(p, &v));
    for (int i = 0; i < 100; i++) pilha_empilhar(p, i);
    CHECAR(pilha_topo(p, &v) && v == 99);
    CHECAR(pilha_desempilhar(p, &v) && v == 99);
    CHECAR(pilha_desempilhar(p, &v) && v == 98);
    pilha_destruir(p);
}

static void testar_fila(void) {
    Fila *f = fila_criar(2);
    int v;
    CHECAR(fila_enfileirar(f, 1));
    CHECAR(fila_enfileirar(f, 2));
    CHECAR(!fila_enfileirar(f, 3));
    CHECAR(fila_desenfileirar(f, &v) && v == 1);
    CHECAR(fila_enfileirar(f, 3)); /* dá a volta no vetor */
    CHECAR(fila_desenfileirar(f, &v) && v == 2);
    CHECAR(fila_desenfileirar(f, &v) && v == 3);
    CHECAR(fila_vazia(f));
    fila_destruir(f);
}

static void testar_arvore(void) {
    NoArvore *r = NULL;
    int vals[] = {8, 3, 10, 1, 6, 14, 4, 7, 13};
    for (int i = 0; i < 9; i++) r = arvore_inserir(r, vals[i]);
    CHECAR(arvore_buscar(r, 6));
    CHECAR(!arvore_buscar(r, 5));
    CHECAR(arvore_altura(r) == 4);
    r = arvore_remover(r, 3); /* nó com dois filhos */
    r = arvore_remover(r, 8); /* raiz */
    int saida[9];
    int n = arvore_em_ordem(r, saida, 0);
    CHECAR(n == 7);
    int esperado[] = {1, 4, 6, 7, 10, 13, 14};
    for (int i = 0; i < n; i++) CHECAR(saida[i] == esperado[i]);
    arvore_destruir(r);
}

int main(void) {
    testar_lista();
    testar_pilha();
    testar_fila();
    testar_arvore();
    printf("%d/%d verificacoes passaram\n", total - falhas, total);
    return falhas ? 1 : 0;
}
