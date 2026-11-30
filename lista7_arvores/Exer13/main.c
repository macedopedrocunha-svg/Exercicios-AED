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

int altura(No *raiz) {
    if (raiz == NULL) {
        return -1;
    }
    int he = altura(raiz->esq);
    int hd = altura(raiz->dir);
    return 1 + (he > hd ? he : hd);
}

int aux_caminho(No *raiz, int alvo, int *caminho, int nivel) {
    if (raiz == NULL) {
        return 0;
    }
    caminho[nivel] = raiz->dado;
    if (raiz->dado == alvo) {
        for (int i = 0; i <= nivel; i++) {
            printf(i == 0 ? "%d" : " -> %d", caminho[i]);
        }
        printf("\n");
        return 1;
    }
    return aux_caminho(raiz->esq, alvo, caminho, nivel + 1) ||
           aux_caminho(raiz->dir, alvo, caminho, nivel + 1);
}

void imprimirCaminho(No *raiz, int alvo) {
    if (raiz == NULL) {
        return;
    }
    int *caminho = (int*) malloc((altura(raiz) + 1) * sizeof(int));
    if (caminho == NULL) {
        return;
    }
    aux_caminho(raiz, alvo, caminho, 0);
    free(caminho);
}

int main() {
    No *raiz = criar_no(10,
                   criar_no(5, criar_no(2, NULL, NULL), criar_no(7, NULL, NULL)),
                   criar_no(15, NULL, NULL));

    printf("Caminho até 7: ");
    imprimirCaminho(raiz, 7);
    printf("Caminho até 15: ");
    imprimirCaminho(raiz, 15);
    printf("Caminho até 99:\n");
    imprimirCaminho(raiz, 99);
    liberar(raiz);

    return 0;
}
