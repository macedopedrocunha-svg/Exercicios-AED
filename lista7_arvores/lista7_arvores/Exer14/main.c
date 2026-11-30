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

No* ancestralComum(No *raiz, int v1, int v2) {
    if (raiz == NULL) {
        return NULL;
    }
    if (raiz->dado == v1 || raiz->dado == v2) {
        return raiz;
    }
    No *esq = ancestralComum(raiz->esq, v1, v2);
    No *dir = ancestralComum(raiz->dir, v1, v2);
    if (esq != NULL && dir != NULL) {
        return raiz;
    }
    return (esq != NULL) ? esq : dir;
}

int main() {
    No *raiz = criar_no(10,
                   criar_no(5, criar_no(2, NULL, NULL), criar_no(7, NULL, NULL)),
                   criar_no(15, NULL, NULL));

    No *lca1 = ancestralComum(raiz, 2, 7);
    No *lca2 = ancestralComum(raiz, 2, 15);
    No *lca3 = ancestralComum(raiz, 5, 7);

    printf("Ancestral comum mais baixo de 2 e 7: %d\n", lca1->dado);
    printf("Ancestral comum mais baixo de 2 e 15: %d\n", lca2->dado);
    printf("Ancestral comum mais baixo de 5 e 7: %d\n", lca3->dado);
    liberar(raiz);

    return 0;
}
