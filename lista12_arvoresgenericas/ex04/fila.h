#ifndef FILA_H
#define FILA_H

#include "arvgen.h"

typedef struct NoFila {
    ArvGen *arv;
    struct NoFila *prox;
} NoFila;

typedef struct {
    NoFila *ini;
    NoFila *fim;
} Fila;

Fila *fila_cria();
int fila_vazia(Fila *f);
void fila_insere(Fila *f, ArvGen *a);
ArvGen *fila_retira(Fila *f);
void fila_libera(Fila *f);

#endif
