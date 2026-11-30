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

int contarNos(No *raiz) {
    if (raiz == NULL) {
        return 0;
    }
    return 1 + contarNos(raiz->esq) + contarNos(raiz->dir);
}

void preencher(No *raiz, int *v, int *i) {
    if (raiz == NULL) {
        return;
    }
    preencher(raiz->esq, v, i);
    v[(*i)++] = raiz->dado;
    preencher(raiz->dir, v, i);
}

void imprimirOrdenado(No *a, No *b) {
    int na = contarNos(a);
    int nb = contarNos(b);
    int *va = (int*) malloc((na + 1) * sizeof(int));
    int *vb = (int*) malloc((nb + 1) * sizeof(int));
    if (va == NULL || vb == NULL) {
        free(va);
        free(vb);
        return;
    }
    int i = 0;
    int j = 0;
    preencher(a, va, &i);
    preencher(b, vb, &j);

    i = 0;
    j = 0;
    while (i < na && j < nb) {
        if (va[i] <= vb[j]) {
            printf("%d ", va[i++]);
        } else {
            printf("%d ", vb[j++]);
        }
    }
    while (i < na) {
        printf("%d ", va[i++]);
    }
    while (j < nb) {
        printf("%d ", vb[j++]);
    }
    printf("\n");

    free(va);
    free(vb);
}

int main() {
    int valoresA[] = {50, 30, 70, 20, 40};
    int valoresB[] = {55, 25, 65, 10, 35};
    No *a = NULL;
    No *b = NULL;
    for (int i = 0; i < 5; i++) {
        a = inserir(a, valoresA[i]);
        b = inserir(b, valoresB[i]);
    }

    printf("Valores das duas árvores em ordem crescente: ");
    imprimirOrdenado(a, b);

    liberar(a);
    liberar(b);

    return 0;
}
