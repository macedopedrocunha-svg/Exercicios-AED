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

int contar_nos(No *raiz) {
    if (raiz == NULL) {
        return 0;
    }
    return 1 + contar_nos(raiz->esq) + contar_nos(raiz->dir);
}

int aux_completa(No *raiz, int indice, int total) {
    if (raiz == NULL) {
        return 1;
    }
    if (indice >= total) {
        return 0;
    }
    return aux_completa(raiz->esq, 2 * indice + 1, total) &&
           aux_completa(raiz->dir, 2 * indice + 2, total);
}

int ehCompleta(No *raiz) {
    return aux_completa(raiz, 0, contar_nos(raiz));
}

int main() {
    No *raiz = criar_no(10,
                   criar_no(5, criar_no(2, NULL, NULL), criar_no(7, NULL, NULL)),
                   criar_no(15, NULL, NULL));

    No *outra = criar_no(10,
                    criar_no(5, NULL, criar_no(7, NULL, NULL)),
                    criar_no(15, NULL, NULL));

    printf("Primeira árvore: %s\n", ehCompleta(raiz) ? "completa" : "não é completa");
    printf("Segunda árvore: %s\n", ehCompleta(outra) ? "completa" : "não é completa");
    liberar(raiz);
    liberar(outra);

    return 0;
}
