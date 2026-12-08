#include <stdlib.h>
#include "fila.h"

Fila *fila_cria() {
    Fila *f = (Fila *)malloc(sizeof(Fila));
    if (f == NULL) {
        return NULL;
    }
    f->ini = NULL;
    f->fim = NULL;
    return f;
}

int fila_vazia(Fila *f) {
    return f->ini == NULL;
}

void fila_insere(Fila *f, ArvGen *a) {
    NoFila *n = (NoFila *)malloc(sizeof(NoFila));
    if (n == NULL) {
        return;
    }
    n->arv = a;
    n->prox = NULL;
    if (f->fim == NULL) {
        f->ini = n;
    } else {
        f->fim->prox = n;
    }
    f->fim = n;
}

ArvGen *fila_retira(Fila *f) {
    NoFila *n;
    ArvGen *a;
    if (fila_vazia(f)) {
        return NULL;
    }
    n = f->ini;
    a = n->arv;
    f->ini = n->prox;
    if (f->ini == NULL) {
        f->fim = NULL;
    }
    free(n);
    return a;
}

void fila_libera(Fila *f) {
    while (!fila_vazia(f)) {
        fila_retira(f);
    }
    free(f);
}
