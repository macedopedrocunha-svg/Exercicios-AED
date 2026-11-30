#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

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

int maiorElemento(No *raiz) {
    if (raiz == NULL) {
        return INT_MIN;
    }
    int maior = raiz->dado;
    int me = maiorElemento(raiz->esq);
    int md = maiorElemento(raiz->dir);
    if (me > maior) {
        maior = me;
    }
    if (md > maior) {
        maior = md;
    }
    return maior;
}

int main() {
    No *raiz = criar_no(10,
                   criar_no(5, criar_no(2, NULL, NULL), criar_no(7, NULL, NULL)),
                   criar_no(15, NULL, NULL));

    printf("Maior elemento da árvore: %d\n", maiorElemento(raiz));
    liberar(raiz);

    return 0;
}
