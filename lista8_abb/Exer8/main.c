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

int piso(No *raiz, int x, int *resultado) {
    int achou = 0;
    while (raiz != NULL) {
        if (raiz->dado == x) {
            *resultado = raiz->dado;
            return 1;
        }
        if (raiz->dado < x) {
            *resultado = raiz->dado;
            achou = 1;
            raiz = raiz->dir;
        } else {
            raiz = raiz->esq;
        }
    }
    return achou;
}

int teto(No *raiz, int x, int *resultado) {
    int achou = 0;
    while (raiz != NULL) {
        if (raiz->dado == x) {
            *resultado = raiz->dado;
            return 1;
        }
        if (raiz->dado > x) {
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

    int buscas[] = {65, 40, 10, 90};
    for (int i = 0; i < 4; i++) {
        int p, t;
        printf("x = %d: ", buscas[i]);
        if (piso(raiz, buscas[i], &p)) {
            printf("piso = %d, ", p);
        } else {
            printf("piso = não existe, ");
        }
        if (teto(raiz, buscas[i], &t)) {
            printf("teto = %d\n", t);
        } else {
            printf("teto = não existe\n");
        }
    }

    liberar(raiz);

    return 0;
}
