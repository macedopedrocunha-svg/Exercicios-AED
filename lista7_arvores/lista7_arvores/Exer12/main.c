#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int dado;
    struct No *esq;
    struct No *dir;
} No;

No* criar_no(int dado, No *esq, No *dir) {
    No *no = (No*) malloc(sizeof(No));
    if (no != NULL) {
        no->dado = dado;
        no->esq = esq;
        no->dir = dir;
    }
    return no;
}

void liberar(No *raiz) {
    if (raiz != NULL) {
        liberar(raiz->esq);
        liberar(raiz->dir);
        free(raiz);
    }
}

int altura(No *raiz) {
    if (raiz == NULL) {
        return -1;
    }
    int he = altura(raiz->esq);
    int hd = altura(raiz->dir);
    return 1 + (he > hd ? he : hd);
}

void aux_soma_nivel(No *raiz, int nivel, int *somas) {
    if (raiz == NULL) {
        return;
    }
    somas[nivel] += raiz->dado;
    aux_soma_nivel(raiz->esq, nivel + 1, somas);
    aux_soma_nivel(raiz->dir, nivel + 1, somas);
}

void somaPorNivel(No *raiz) {
    if (raiz == NULL) {
        return;
    }
    int niveis = altura(raiz) + 1;
    int *somas = (int*) calloc(niveis, sizeof(int));
    if (somas == NULL) {
        return;
    }
    aux_soma_nivel(raiz, 0, somas);
    for (int i = 0; i < niveis; i++) {
        printf("Nível %d: %d\n", i, somas[i]);
    }
    free(somas);
}

int main() {
    No *raiz = criar_no(10,
                   criar_no(5, criar_no(2, NULL, NULL), criar_no(7, NULL, NULL)),
                   criar_no(15, NULL, NULL));

    somaPorNivel(raiz);
    liberar(raiz);

    return 0;
}
