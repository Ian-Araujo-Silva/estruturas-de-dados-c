#include <stdio.h>
#include "lista.h"
#include "pilha.h"
#include "fila.h"
#include "arvore.h"

/* Verifica se os parênteses de uma expressão estão balanceados usando a pilha. */
static int balanceada(const char *expr) {
    Pilha *p = pilha_criar();
    int ok = 1, lixo;
    for (const char *c = expr; *c && ok; c++) {
        if (*c == '(') pilha_empilhar(p, *c);
        else if (*c == ')' && !pilha_desempilhar(p, &lixo)) ok = 0;
    }
    ok = ok && pilha_vazia(p);
    pilha_destruir(p);
    return ok;
}

int main(void) {
    printf("== Lista ligada ==\n");
    Lista *l = lista_criar();
    for (int i = 1; i <= 5; i++) lista_inserir_fim(l, i * 10);
    lista_imprimir(l);
    lista_remover(l, 30);
    lista_inverter(l);
    printf("Sem o 30 e invertida: ");
    lista_imprimir(l);
    lista_destruir(l);

    printf("\n== Pilha ==\n");
    const char *exprs[] = {"((a+b)*(c-d))", "(a+b))(", "((x)"};
    for (int i = 0; i < 3; i++)
        printf("%-15s balanceada? %s\n", exprs[i], balanceada(exprs[i]) ? "sim" : "nao");

    printf("\n== Fila circular ==\n");
    Fila *f = fila_criar(3);
    for (int i = 1; i <= 4; i++)
        printf("enfileirar(%d): %s\n", i, fila_enfileirar(f, i) ? "ok" : "fila cheia");
    int v;
    while (fila_desenfileirar(f, &v)) printf("saiu %d\n", v);
    fila_destruir(f);

    printf("\n== Arvore binaria de busca ==\n");
    int valores[] = {50, 30, 70, 20, 40, 60, 80};
    NoArvore *raiz = NULL;
    for (int i = 0; i < 7; i++) raiz = arvore_inserir(raiz, valores[i]);
    int ordenados[7];
    int n = arvore_em_ordem(raiz, ordenados, 0);
    printf("Em ordem: ");
    for (int i = 0; i < n; i++) printf("%d ", ordenados[i]);
    printf("\nAltura: %d | contem 60? %s\n", arvore_altura(raiz),
           arvore_buscar(raiz, 60) ? "sim" : "nao");
    arvore_destruir(raiz);
    return 0;
}
