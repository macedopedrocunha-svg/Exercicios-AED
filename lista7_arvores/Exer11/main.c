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

int arvoresIdenticas(No *a, No *b) {
    if (a == NULL && b == NULL) {
        return 1;
    }
    if (a == NULL || b == NULL) {
        return 0;
    }
    return a->dado == b->dado &&
           arvoresIdenticas(a->esq, b->esq) &&
           arvoresIdenticas(a->dir, b->dir);
}

int main() {
    No *raiz = criar_no(10,
                   criar_no(5, criar_no(2, NULL, NULL), criar_no(7, NULL, NULL)),
                   criar_no(15, NULL, NULL));

    No *igual = criar_no(10,
                    criar_no(5, criar_no(2, NULL, NULL), criar_no(7, NULL, NULL)),
                    criar_no(15, NULL, NULL));

    No *diferente = criar_no(10,
                        criar_no(5, criar_no(2, NULL, NULL), criar_no(8, NULL, NULL)),
                        criar_no(15, NULL, NULL));

    printf("Primeira e segunda: %s\n", arvoresIdenticas(raiz, igual) ? "idênticas" : "diferentes");
    printf("Primeira e terceira: %s\n", arvoresIdenticas(raiz, diferente) ? "idênticas" : "diferentes");
    liberar(raiz);
    liberar(igual);
    liberar(diferente);

    return 0;
}
