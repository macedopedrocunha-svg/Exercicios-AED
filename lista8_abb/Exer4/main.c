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

int altura(No *raiz) {
    if (raiz == NULL) {
        return -1;
    }
    int he = altura(raiz->esq);
    int hd = altura(raiz->dir);
    return 1 + (he > hd ? he : hd);
}

int main() {
    int embaralhados[] = {5, 3, 8, 1, 4, 7, 9, 2, 6, 10};
    No *crescente = NULL;
    No *embaralhada = NULL;

    for (int i = 1; i <= 10; i++) {
        crescente = inserir(crescente, i);
    }
    for (int i = 0; i < 10; i++) {
        embaralhada = inserir(embaralhada, embaralhados[i]);
    }

    printf("Altura inserindo de 1 a 10 em ordem crescente: %d\n", altura(crescente));
    printf("Altura inserindo os mesmos valores embaralhados: %d\n", altura(embaralhada));

    liberar(crescente);
    liberar(embaralhada);

    return 0;
}
