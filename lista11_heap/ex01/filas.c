#include <stdlib.h>
#include "filas.h"

ListaNaoOrdenada *criaNaoOrdenada(int cap) {
    ListaNaoOrdenada *l = (ListaNaoOrdenada *)malloc(sizeof(ListaNaoOrdenada));
    l->v = (int *)malloc(sizeof(int) * cap);
    l->n = 0;
    l->cap = cap;
    l->custo = 0;
    return l;
}

void inserirNaoOrdenada(ListaNaoOrdenada *l, int valor) {
    if (l->n == l->cap) {
        return;
    }
    l->v[l->n] = valor;
    l->n++;
    l->custo++;
}

int removerNaoOrdenada(ListaNaoOrdenada *l) {
    int i;
    int melhor = 0;
    int valor;
    for (i = 0; i < l->n; i++) {
        l->custo++;
        if (l->v[i] > l->v[melhor]) {
            melhor = i;
        }
    }
    valor = l->v[melhor];
    l->v[melhor] = l->v[l->n - 1];
    l->n--;
    l->custo++;
    return valor;
}

void liberaNaoOrdenada(ListaNaoOrdenada *l) {
    free(l->v);
    free(l);
}

ListaOrdenada *criaOrdenada(int cap) {
    ListaOrdenada *l = (ListaOrdenada *)malloc(sizeof(ListaOrdenada));
    l->v = (int *)malloc(sizeof(int) * cap);
    l->n = 0;
    l->cap = cap;
    l->custo = 0;
    return l;
}

void inserirOrdenada(ListaOrdenada *l, int valor) {
    int j;
    if (l->n == l->cap) {
        return;
    }
    j = l->n;
    l->custo++;
    while (j > 0 && l->v[j - 1] > valor) {
        l->v[j] = l->v[j - 1];
        j--;
        l->custo++;
    }
    l->v[j] = valor;
    l->n++;
}

int removerOrdenada(ListaOrdenada *l) {
    l->custo++;
    l->n--;
    return l->v[l->n];
}

void liberaOrdenada(ListaOrdenada *l) {
    free(l->v);
    free(l);
}

MultiFilas *criaMultiFilas(int niveis) {
    int i;
    MultiFilas *m = (MultiFilas *)malloc(sizeof(MultiFilas));
    m->ini = (NoFila **)malloc(sizeof(NoFila *) * niveis);
    m->fim = (NoFila **)malloc(sizeof(NoFila *) * niveis);
    for (i = 0; i < niveis; i++) {
        m->ini[i] = NULL;
        m->fim[i] = NULL;
    }
    m->niveis = niveis;
    m->total = 0;
    m->custo = 0;
    return m;
}

void inserirMultiFilas(MultiFilas *m, int valor) {
    NoFila *novo = (NoFila *)malloc(sizeof(NoFila));
    novo->valor = valor;
    novo->prox = NULL;
    if (m->fim[valor] == NULL) {
        m->ini[valor] = novo;
    } else {
        m->fim[valor]->prox = novo;
    }
    m->fim[valor] = novo;
    m->total++;
    m->custo++;
}

int removerMultiFilas(MultiFilas *m) {
    int p = m->niveis - 1;
    NoFila *remover;
    int valor;
    while (p >= 0 && m->ini[p] == NULL) {
        p--;
        m->custo++;
    }
    m->custo++;
    remover = m->ini[p];
    valor = remover->valor;
    m->ini[p] = remover->prox;
    if (m->ini[p] == NULL) {
        m->fim[p] = NULL;
    }
    free(remover);
    m->total--;
    return valor;
}

void liberaMultiFilas(MultiFilas *m) {
    int i;
    for (i = 0; i < m->niveis; i++) {
        NoFila *aux = m->ini[i];
        while (aux != NULL) {
            NoFila *prox = aux->prox;
            free(aux);
            aux = prox;
        }
    }
    free(m->ini);
    free(m->fim);
    free(m);
}
