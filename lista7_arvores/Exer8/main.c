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

int ehCheia(No *raiz) {
    if (raiz == NULL) {
        return 1;
    }
    if ((raiz->esq == NULL) != (raiz->dir == NULL)) {
        return 0;
    }
    return ehCheia(raiz->esq) && ehCheia(raiz->dir);
}

int main() {
    No *raiz = criar_no(10,
                   criar_no(5, criar_no(2, NULL, NULL), criar_no(7, NULL, NULL)),
                   criar_no(15, NULL, NULL));

    No *outra = criar_no(10,
                    criar_no(5, criar_no(2, NULL, NULL), NULL),
                    criar_no(15, NULL, NULL));

    printf("Primeira árvore: %s\n", ehCheia(raiz) ? "cheia" : "não é cheia");
    printf("Segunda árvore: %s\n", ehCheia(outra) ? "cheia" : "não é cheia");
    liberar(raiz);
    liberar(outra);

    return 0;
}
