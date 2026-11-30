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

int sucessor(No *raiz, int valor, int *resultado) {
    int achou = 0;
    while (raiz != NULL) {
        if (valor < raiz->dado) {
            *resultado = raiz->dado;
            achou = 1;
            raiz = raiz->esq;
        } else {
            raiz = raiz->dir;
        }
    }
    return achou;
}

int main() {
    int valores[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(valores) / sizeof(valores[0]);
    No *raiz = NULL;
    for (int i = 0; i < n; i++) {
        raiz = inserir(raiz, valores[i]);
    }

    int buscas[] = {20, 40, 50, 35, 80};
    for (int i = 0; i < 5; i++) {
        int suc;
        if (sucessor(raiz, buscas[i], &suc)) {
            printf("Sucessor de %d: %d\n", buscas[i], suc);
        } else {
            printf("Sucessor de %d: não existe\n", buscas[i]);
        }
    }

    liberar(raiz);

    return 0;
}
