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

int existeCaminhoSoma(No *raiz, int alvo) {
    if (raiz == NULL) {
        return 0;
    }
    if (raiz->esq == NULL && raiz->dir == NULL) {
        return raiz->dado == alvo;
    }
    return existeCaminhoSoma(raiz->esq, alvo - raiz->dado) ||
           existeCaminhoSoma(raiz->dir, alvo - raiz->dado);
}

int main() {
    No *raiz = criar_no(10,
                   criar_no(5, criar_no(2, NULL, NULL), criar_no(7, NULL, NULL)),
                   criar_no(15, NULL, NULL));

    int alvos[] = {17, 22, 25, 20};
    for (int i = 0; i < 4; i++) {
        printf("Existe caminho da raiz até uma folha com soma %d? %s\n",
               alvos[i], existeCaminhoSoma(raiz, alvos[i]) ? "Sim" : "Não");
    }
    liberar(raiz);

    return 0;
}
