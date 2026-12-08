#include <stdio.h>
#include <stdlib.h>
#include "arvgen.h"

ArvGen *arv_cria(char c) {
    ArvGen *a = (ArvGen *)malloc(sizeof(ArvGen));
    if (a == NULL) {
        return NULL;
    }
    a->info = c;
    a->prim = NULL;
    a->prox = NULL;
    return a;
}

void arv_insere(ArvGen *a, ArvGen *f) {
    ArvGen *p;
    if (a == NULL || f == NULL) {
        return;
    }
    if (a->prim == NULL) {
        a->prim = f;
        return;
    }
    p = a->prim;
    while (p->prox != NULL) {
        p = p->prox;
    }
    p->prox = f;
}

void arv_imprime(ArvGen *a) {
    ArvGen *p;
    if (a == NULL) {
        printf("<>");
        return;
    }
    printf("<%c", a->info);
    for (p = a->prim; p != NULL; p = p->prox) {
        arv_imprime(p);
    }
    printf(">");
}

void arv_libera(ArvGen *a) {
    ArvGen *p;
    ArvGen *t;
    if (a == NULL) {
        return;
    }
    p = a->prim;
    while (p != NULL) {
        t = p->prox;
        arv_libera(p);
        p = t;
    }
    free(a);
}

int arv_altura(ArvGen *a) {
    int max = -1;
    ArvGen *p;
    for (p = a; p != NULL; p = p->prox) {
        int h = 1 + arv_altura(p->prim);
        if (h > max) {
            max = h;
        }
    }
    return max;
}
