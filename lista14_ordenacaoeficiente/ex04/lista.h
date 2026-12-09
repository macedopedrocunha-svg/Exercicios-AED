#ifndef LISTA_H
#define LISTA_H

typedef struct No {
    int valor;
    struct No *prox;
} No;

No *lista_inserir_fim(No *cab, int valor);
No *lista_merge_sort(No *cab);
void lista_imprimir(const No *cab);
void lista_liberar(No *cab);

#endif
