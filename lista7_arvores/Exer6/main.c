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

void aux_internos_externos(No *raiz, int *internos, int *externos) {
    if (raiz == NULL) {
        return;
    }
    if (raiz->esq == NULL && raiz->dir == NULL) {
        (*externos)++;
    } else {
        (*internos)++;
    }
    aux_internos_externos(raiz->esq, internos, externos);
    aux_internos_externos(raiz->dir, internos, externos);
}

void contarInternosExternos(No *raiz) {
    int internos = 0;
    int externos = 0;
    aux_internos_externos(raiz, &internos, &externos);
    printf("Nós internos: %d\n", internos);
    printf("Nós externos (folhas): %d\n", externos);
}

int main() {
    No *raiz = criar_no(10,
                   criar_no(5, criar_no(2, NULL, NULL), criar_no(7, NULL, NULL)),
                   criar_no(15, NULL, NULL));

    contarInternosExternos(raiz);
    liberar(raiz);

    return 0;
}
