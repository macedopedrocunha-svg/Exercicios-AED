#include <stdlib.h>
#include "avl.h"

static int hn(NoAvl *n) {
    return n == NULL ? 0 : n->h;
}

static void atualiza(NoAvl *n) {
    int e = hn(n->esq);
    int d = hn(n->dir);
    n->h = 1 + (e > d ? e : d);
}

static NoAvl *rotDir(NoAvl *y, int *rotacoes) {
    NoAvl *x = y->esq;
    y->esq = x->dir;
    x->dir = y;
    atualiza(y);
    atualiza(x);
    (*rotacoes)++;
    return x;
}

static NoAvl *rotEsq(NoAvl *x, int *rotacoes) {
    NoAvl *y = x->dir;
    x->dir = y->esq;
    y->esq = x;
    atualiza(x);
    atualiza(y);
    (*rotacoes)++;
    return y;
}

NoAvl *inserirAvl(NoAvl *raiz, int chave, int *rotacoes) {
    int fb;
    if (raiz == NULL) {
        NoAvl *novo = (NoAvl *)malloc(sizeof(NoAvl));
        novo->chave = chave;
        novo->h = 1;
        novo->esq = NULL;
        novo->dir = NULL;
        return novo;
    }
    if (chave < raiz->chave) {
        raiz->esq = inserirAvl(raiz->esq, chave, rotacoes);
    } else if (chave > raiz->chave) {
        raiz->dir = inserirAvl(raiz->dir, chave, rotacoes);
    } else {
        return raiz;
    }
    atualiza(raiz);
    fb = hn(raiz->esq) - hn(raiz->dir);
    if (fb > 1) {
        if (hn(raiz->esq->esq) < hn(raiz->esq->dir)) {
            raiz->esq = rotEsq(raiz->esq, rotacoes);
        }
        return rotDir(raiz, rotacoes);
    }
    if (fb < -1) {
        if (hn(raiz->dir->dir) < hn(raiz->dir->esq)) {
            raiz->dir = rotDir(raiz->dir, rotacoes);
        }
        return rotEsq(raiz, rotacoes);
    }
    return raiz;
}

int alturaAvl(NoAvl *raiz) {
    return hn(raiz);
}

void liberaAvl(NoAvl *raiz) {
    if (raiz == NULL) {
        return;
    }
    liberaAvl(raiz->esq);
    liberaAvl(raiz->dir);
    free(raiz);
}
