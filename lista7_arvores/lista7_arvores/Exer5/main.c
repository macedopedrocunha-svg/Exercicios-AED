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

int contarNosDoisFilhos(No *raiz) {
    if (raiz == NULL) {
        return 0;
    }
    int conta = (raiz->esq != NULL && raiz->dir != NULL) ? 1 : 0;
    return conta + contarNosDoisFilhos(raiz->esq) + contarNosDoisFilhos(raiz->dir);
}

int main() {
    No *raiz = criar_no(10,
                   criar_no(5, criar_no(2, NULL, NULL), criar_no(7, NULL, NULL)),
                   criar_no(15, NULL, NULL));

    printf("Nós com exatamente dois filhos: %d\n", contarNosDoisFilhos(raiz));
    liberar(raiz);

    return 0;
}
