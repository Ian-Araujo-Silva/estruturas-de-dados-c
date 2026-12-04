# 🧱 Estruturas de Dados em C
[![Testes](https://github.com/Ian-Araujo-Silva/estruturas-de-dados-c/actions/workflows/testes.yml/badge.svg)](https://github.com/Ian-Araujo-Silva/estruturas-de-dados-c/actions/workflows/testes.yml)

Implementações das estruturas de dados clássicas em C puro, com testes e um programa de demonstração.

| Estrutura | Arquivo | Destaques |
|---|---|---|
| Lista ligada | [`src/lista.c`](src/lista.c) | Inserção no início/fim, remoção, busca e inversão in-place |
| Pilha | [`src/pilha.c`](src/pilha.c) | Vetor dinâmico que dobra de tamanho com `realloc` |
| Fila circular | [`src/fila.c`](src/fila.c) | Capacidade fixa, índices com módulo |
| Árvore binária de busca | [`src/arvore.c`](src/arvore.c) | Inserção, busca, remoção (inclusive nó com dois filhos), altura e percurso em ordem |

A demonstração usa a pilha para verificar se os parênteses de uma expressão estão balanceados.

## Estrutura

```
include/   cabeçalhos (.h) com a interface de cada estrutura
src/       implementações + main.c (demonstração)
tests/     testes automáticos
```

## Como rodar

Com `make`:

```bash
make        # compila a demonstração
./demo
make test   # roda os testes
```

Sem `make`:

```bash
gcc -Wall -Iinclude src/*.c -o demo && ./demo
gcc -Wall -Iinclude src/lista.c src/pilha.c src/fila.c src/arvore.c tests/testes.c -o testes && ./testes
```
