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

int altura(No *raiz) {
    if (raiz == NULL) {
        return -1;
    }
    int he = altura(raiz->esq);
    int hd = altura(raiz->dir);
    return 1 + (he > hd ? he : hd);
}

int ehPerfeita(No *raiz) {
    int h = altura(raiz);
    int n = contar_nos(raiz);
    return n == (1 << (h + 1)) - 1;
}

int main() {
    No *raiz = criar_no(10,
                   criar_no(5, criar_no(2, NULL, NULL), criar_no(7, NULL, NULL)),
                   criar_no(15, NULL, NULL));

    No *perfeita = criar_no(10,
                       criar_no(5, criar_no(2, NULL, NULL), criar_no(7, NULL, NULL)),
                       criar_no(15, criar_no(12, NULL, NULL), criar_no(20, NULL, NULL)));

    printf("Primeira árvore: %s\n", ehPerfeita(raiz) ? "perfeita" : "não é perfeita");
    printf("Segunda árvore: %s\n", ehPerfeita(perfeita) ? "perfeita" : "não é perfeita");
    liberar(raiz);
    liberar(perfeita);

    return 0;
}
