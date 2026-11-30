#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct No {
    int dado;
    struct No *esq;
    struct No *dir;
} No;

No* criar_no(int dado) {
    No *no = (No*) malloc(sizeof(No));
    if (no != NULL) {
        no->dado = dado;
        no->esq = NULL;
        no->dir = NULL;
    }
    return no;
}

No* inserir(No *raiz, int valor) {
    No *atual = raiz;
    No *pai = NULL;
    while (atual != NULL) {
        if (valor == atual->dado) {
            return raiz;
        }
        pai = atual;
        atual = (valor < atual->dado) ? atual->esq : atual->dir;
    }
    No *novo = criar_no(valor);
    if (novo == NULL) {
        return raiz;
    }
    if (pai == NULL) {
        return novo;
    }
    if (valor < pai->dado) {
        pai->esq = novo;
    } else {
        pai->dir = novo;
    }
    return raiz;
}

void liberar(No *raiz) {
    if (raiz != NULL) {
        liberar(raiz->esq);
        liberar(raiz->dir);
        free(raiz);
    }
}

int maiorRecursivo(No *raiz) {
    if (raiz == NULL) {
        return INT_MIN;
    }
    if (raiz->dir == NULL) {
        return raiz->dado;
    }
    return maiorRecursivo(raiz->dir);
}

int maiorIterativo(No *raiz) {
    if (raiz == NULL) {
        return INT_MIN;
    }
    while (raiz->dir != NULL) {
        raiz = raiz->dir;
    }
    return raiz->dado;
}

int main() {
    int valores[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(valores) / sizeof(valores[0]);
    No *raiz = NULL;
    for (int i = 0; i < n; i++) {
        raiz = inserir(raiz, valores[i]);
    }

    printf("Maior elemento (recursivo): %d\n", maiorRecursivo(raiz));
    printf("Maior elemento (iterativo): %d\n", maiorIterativo(raiz));

    liberar(raiz);

    return 0;
}
