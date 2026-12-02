#include <stdio.h>
#include <stdlib.h>

typedef struct no {
    int chave;
    int altura;
    struct no *esq;
    struct no *dir;
} No;

int altura(No *n) {
    return (n == NULL) ? -1 : n->altura;
}

void atualizarAltura(No *n) {
    int he = altura(n->esq);
    int hd = altura(n->dir);
    n->altura = 1 + (he > hd ? he : hd);
}

int fator(No *n) {
    return (n == NULL) ? 0 : altura(n->esq) - altura(n->dir);
}

No* criarNo(int chave) {
    No *no = (No*) malloc(sizeof(No));
    if (no != NULL) {
        no->chave = chave;
        no->altura = 0;
        no->esq = NULL;
        no->dir = NULL;
    }
    return no;
}

No* rotacaoDireita(No *y) {
    No *x = y->esq;
    y->esq = x->dir;
    x->dir = y;
    atualizarAltura(y);
    atualizarAltura(x);
    return x;
}

No* rotacaoEsquerda(No *x) {
    No *y = x->dir;
    x->dir = y->esq;
    y->esq = x;
    atualizarAltura(x);
    atualizarAltura(y);
    return y;
}

No* balancear(No *n) {
    atualizarAltura(n);
    int fb = fator(n);
    if (fb > 1) {
        if (fator(n->esq) < 0) {
            n->esq = rotacaoEsquerda(n->esq);
        }
        return rotacaoDireita(n);
    }
    if (fb < -1) {
        if (fator(n->dir) > 0) {
            n->dir = rotacaoDireita(n->dir);
        }
        return rotacaoEsquerda(n);
    }
    return n;
}

No* insereAVL(No *raiz, int chave) {
    if (raiz == NULL) {
        return criarNo(chave);
    }
    if (chave < raiz->chave) {
        raiz->esq = insereAVL(raiz->esq, chave);
    } else if (chave > raiz->chave) {
        raiz->dir = insereAVL(raiz->dir, chave);
    } else {
        return raiz;
    }
    return balancear(raiz);
}

No* menorNo(No *raiz) {
    while (raiz->esq != NULL) {
        raiz = raiz->esq;
    }
    return raiz;
}

No* removeAVL(No *raiz, int chave) {
    if (raiz == NULL) {
        return NULL;
    }
    if (chave < raiz->chave) {
        raiz->esq = removeAVL(raiz->esq, chave);
    } else if (chave > raiz->chave) {
        raiz->dir = removeAVL(raiz->dir, chave);
    } else {
        if (raiz->esq == NULL || raiz->dir == NULL) {
            No *filho = (raiz->esq != NULL) ? raiz->esq : raiz->dir;
            free(raiz);
            return filho;
        }
        No *sucessor = menorNo(raiz->dir);
        raiz->chave = sucessor->chave;
        raiz->dir = removeAVL(raiz->dir, sucessor->chave);
    }
    return balancear(raiz);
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
        printf("%d ", raiz->chave);
        emOrdem(raiz->dir);
    }
}

void desenhar(No *n, int nivel) {
    if (n == NULL) {
        return;
    }
    desenhar(n->dir, nivel + 1);
    printf("    ");
    for (int i = 0; i < nivel; i++) {
        printf("      ");
    }
    printf("%d (FB=%d)\n", n->chave, fator(n));
    desenhar(n->esq, nivel + 1);
}

int validar(No *n, long min, long max, int *h) {
    if (n == NULL) {
        *h = -1;
        return 1;
    }
    if (n->chave <= min || n->chave >= max) {
        return 0;
    }
    int he;
    int hd;
    if (!validar(n->esq, min, n->chave, &he) || !validar(n->dir, n->chave, max, &hd)) {
        return 0;
    }
    *h = 1 + (he > hd ? he : hd);
    return n->altura == *h && abs(he - hd) <= 1;
}

int ehAVL(No *raiz) {
    int h;
    return validar(raiz, -2147483648L, 2147483647L + 1L, &h);
}

void relatorio(No *raiz) {
    printf("Em ordem: ");
    emOrdem(raiz);
    printf("\nAltura da árvore: %d\n", altura(raiz));
    printf("Árvore AVL válida: %s\n", ehAVL(raiz) ? "Sim" : "Não");
    printf("Estrutura:\n");
    if (raiz == NULL) {
        printf("    (vazia)\n");
    } else {
        desenhar(raiz, 0);
    }
    printf("\n");
}

int main() {
    int chaves[] = {20, 10, 30, 5, 15, 25, 35, 3, 7, 12, 17, 1};
    int n = sizeof(chaves) / sizeof(chaves[0]);
    No *raiz = NULL;

    for (int i = 0; i < n; i++) {
        raiz = insereAVL(raiz, chaves[i]);
    }
    printf("Árvore inicial\n");
    relatorio(raiz);

    int remocoes[] = {35, 30, 20, 25, 99, 12, 17, 15, 1, 3};
    int total = sizeof(remocoes) / sizeof(remocoes[0]);
    for (int i = 0; i < total; i++) {
        printf("Removendo %d\n", remocoes[i]);
        raiz = removeAVL(raiz, remocoes[i]);
        relatorio(raiz);
    }

    liberar(raiz);

    return 0;
}
