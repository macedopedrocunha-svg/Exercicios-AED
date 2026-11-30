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

void emOrdem(No *raiz) {
    if (raiz != NULL) {
        emOrdem(raiz->esq);
        printf("%d ", raiz->dado);
        emOrdem(raiz->dir);
    }
}

No* menorNo(No *raiz) {
    while (raiz->esq != NULL) {
        raiz = raiz->esq;
    }
    return raiz;
}

No* remover(No *raiz, int valor) {
    if (raiz == NULL) {
        return NULL;
    }
    if (valor < raiz->dado) {
        raiz->esq = remover(raiz->esq, valor);
    } else if (valor > raiz->dado) {
        raiz->dir = remover(raiz->dir, valor);
    } else {
        if (raiz->esq == NULL && raiz->dir == NULL) {
            free(raiz);
            return NULL;
        }
        if (raiz->esq == NULL) {
            No *filho = raiz->dir;
            free(raiz);
            return filho;
        }
        if (raiz->dir == NULL) {
            No *filho = raiz->esq;
            free(raiz);
            return filho;
        }
        No *sucessor = menorNo(raiz->dir);
        raiz->dado = sucessor->dado;
        raiz->dir = remover(raiz->dir, sucessor->dado);
    }
    return raiz;
}

int main() {
    int valores[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(valores) / sizeof(valores[0]);
    No *raiz = NULL;
    for (int i = 0; i < n; i++) {
        raiz = inserir(raiz, valores[i]);
    }

    printf("Árvore original: ");
    emOrdem(raiz);
    printf("\n");

    raiz = remover(raiz, 20);
    printf("Após remover 20 (folha): ");
    emOrdem(raiz);
    printf("\n");

    raiz = remover(raiz, 30);
    printf("Após remover 30 (um filho): ");
    emOrdem(raiz);
    printf("\n");

    raiz = remover(raiz, 50);
    printf("Após remover 50 (dois filhos): ");
    emOrdem(raiz);
    printf("\n");

    raiz = remover(raiz, 99);
    printf("Após remover 99 (inexistente): ");
    emOrdem(raiz);
    printf("\n");

    liberar(raiz);

    return 0;
}
