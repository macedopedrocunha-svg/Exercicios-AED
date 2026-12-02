#include <stdio.h>
#include <stdlib.h>

typedef struct no {
    int chave;
    struct no *esq;
    struct no *dir;
} No;

No* criarNo(int chave, No *esq, No *dir) {
    No *no = (No*) malloc(sizeof(No));
    if (no != NULL) {
        no->chave = chave;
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

int verificar(No *raiz, int *altura) {
    if (raiz == NULL) {
        *altura = -1;
        return 1;
    }
    int he;
    int hd;
    if (!verificar(raiz->esq, &he) || !verificar(raiz->dir, &hd)) {
        return 0;
    }
    *altura = 1 + (he > hd ? he : hd);
    return abs(he - hd) <= 1;
}

int estaBalanceada(No *raiz) {
    int altura;
    return verificar(raiz, &altura);
}

int main() {
    No *vazia = NULL;

    No *balanceada = criarNo(10,
                         criarNo(5, criarNo(2, NULL, NULL), criarNo(7, NULL, NULL)),
                         criarNo(15, NULL, NULL));

    No *raizDesbalanceada = criarNo(10,
                                criarNo(5, criarNo(2, criarNo(1, NULL, NULL), NULL), NULL),
                                NULL);

    No *filhoDesbalanceado = criarNo(10,
                                 criarNo(5, criarNo(3, criarNo(1, NULL, NULL), NULL), NULL),
                                 criarNo(15, criarNo(12, NULL, NULL), criarNo(20, NULL, NULL)));

    printf("Árvore vazia: %s\n", estaBalanceada(vazia) ? "balanceada" : "não balanceada");
    printf("Árvore balanceada: %s\n", estaBalanceada(balanceada) ? "balanceada" : "não balanceada");
    printf("Raiz desbalanceada: %s\n", estaBalanceada(raizDesbalanceada) ? "balanceada" : "não balanceada");
    printf("Raiz balanceada, mas nó interno desbalanceado: %s\n",
           estaBalanceada(filhoDesbalanceado) ? "balanceada" : "não balanceada");

    liberar(balanceada);
    liberar(raizDesbalanceada);
    liberar(filhoDesbalanceado);

    return 0;
}
