#include <stdio.h>
#include <stdlib.h>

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

No* ancestralComum(No *raiz, int v1, int v2) {
    while (raiz != NULL) {
        if (v1 < raiz->dado && v2 < raiz->dado) {
            raiz = raiz->esq;
        } else if (v1 > raiz->dado && v2 > raiz->dado) {
            raiz = raiz->dir;
        } else {
            return raiz;
        }
    }
    return NULL;
}

int main() {
    int valores[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(valores) / sizeof(valores[0]);
    No *raiz = NULL;
    for (int i = 0; i < n; i++) {
        raiz = inserir(raiz, valores[i]);
    }

    int pares[][2] = {{20, 40}, {20, 60}, {60, 80}, {30, 40}};
    for (int i = 0; i < 4; i++) {
        No *lca = ancestralComum(raiz, pares[i][0], pares[i][1]);
        printf("Ancestral comum mais baixo de %d e %d: %d\n", pares[i][0], pares[i][1], lca->dado);
    }

    liberar(raiz);

    return 0;
}
