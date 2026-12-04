#ifndef LISTA_H
#define LISTA_H
#include <stdbool.h>

/* Lista simplesmente ligada de inteiros. */
typedef struct NoLista {
    int valor;
    struct NoLista *prox;
} NoLista;

typedef struct {
    NoLista *inicio;
    int tamanho;
} Lista;

Lista *lista_criar(void);
void lista_inserir_inicio(Lista *l, int valor);
void lista_inserir_fim(Lista *l, int valor);
bool lista_remover(Lista *l, int valor);
bool lista_contem(const Lista *l, int valor);
void lista_inverter(Lista *l);
void lista_imprimir(const Lista *l);
void lista_destruir(Lista *l);

#endif
