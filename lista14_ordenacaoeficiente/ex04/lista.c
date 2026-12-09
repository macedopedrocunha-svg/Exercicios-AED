#include <stdio.h>
#include <stdlib.h>
#include "lista.h"

No *lista_inserir_fim(No *cab, int valor)
{
    No *novo = malloc(sizeof(No)), *p;
    novo->valor = valor;
    novo->prox = NULL;
    if (!cab)
        return novo;
    for (p = cab; p->prox; p = p->prox)
        ;
    p->prox = novo;
    return cab;
}

static No *dividir(No *cab)
{
    No *lento = cab, *rapido = cab->prox, *meio;
    while (rapido && rapido->prox) {
        lento = lento->prox;
        rapido = rapido->prox->prox;
    }
    meio = lento->prox;
    lento->prox = NULL;
    return meio;
}

static No *intercalar(No *a, No *b)
{
    No ficticio, *cauda = &ficticio;
    ficticio.prox = NULL;
    while (a && b) {
        if (b->valor < a->valor) {
            cauda->prox = b;
            b = b->prox;
        } else {
            cauda->prox = a;
            a = a->prox;
        }
        cauda = cauda->prox;
    }
    cauda->prox = a ? a : b;
    return ficticio.prox;
}

No *lista_merge_sort(No *cab)
{
    No *meio;
    if (!cab || !cab->prox)
        return cab;
    meio = dividir(cab);
    cab = lista_merge_sort(cab);
    meio = lista_merge_sort(meio);
    return intercalar(cab, meio);
}

void lista_imprimir(const No *cab)
{
    for (; cab; cab = cab->prox)
        printf("%d ", cab->valor);
    printf("\n");
}

void lista_liberar(No *cab)
{
    No *p;
    while (cab) {
        p = cab->prox;
        free(cab);
        cab = p;
    }
}
