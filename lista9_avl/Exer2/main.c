#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int chave;
    struct No *esq;
    struct No *dir;
} No;

No *arvore = NULL;

No *fotoNo[64];
int fotoAltura[64];
int fotoTotal = 0;

No* criarNo(int chave) {
    No *no = (No*) malloc(sizeof(No));
    if (no != NULL) {
        no->chave = chave;
        no->esq = NULL;
        no->dir = NULL;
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

int altura(No *n) {
    if (n == NULL) {
        return -1;
    }
    int he = altura(n->esq);
    int hd = altura(n->dir);
    return 1 + (he > hd ? he : hd);
}

int fator(No *n) {
    return altura(n->esq) - altura(n->dir);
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

void mostrarArvore() {
    if (arvore == NULL) {
        printf("    (vazia)\n");
    } else {
        desenhar(arvore, 0);
    }
}

void coletar(No *n) {
    if (n == NULL) {
        return;
    }
    fotoNo[fotoTotal] = n;
    fotoAltura[fotoTotal] = altura(n);
    fotoTotal++;
    coletar(n->esq);
    coletar(n->dir);
}

void tirarFoto() {
    fotoTotal = 0;
    coletar(arvore);
}

int alturaFoto(No *n) {
    for (int i = 0; i < fotoTotal; i++) {
        if (fotoNo[i] == n) {
            return fotoAltura[i];
        }
    }
    return -1;
}

No* rotacaoDireita(No *y) {
    No *x = y->esq;
    y->esq = x->dir;
    x->dir = y;
    return x;
}

No* rotacaoEsquerda(No *x) {
    No *y = x->dir;
    x->dir = y->esq;
    y->esq = x;
    return y;
}

void rebalancar(No **p) {
    No *n = *p;
    int fb = fator(n);
    if (fb >= -1 && fb <= 1) {
        return;
    }
    No *filho = (fb > 0) ? n->esq : n->dir;
    int fbFilho = fator(filho);
    int antes = alturaFoto(n);

    printf("\n  Desbalanceamento detectado.\n");
    printf("  Árvore antes da rotação (cada nó com seu FB):\n");
    mostrarArvore();
    printf("  Pivô: %d (FB = %d)\n", n->chave, fb);
    printf("  Filho do pivô no lado mais alto: %d (FB = %d)\n", filho->chave, fbFilho);

    if (fb > 0 && fbFilho >= 0) {
        printf("  Caso: esquerda-esquerda (LL)\n");
        printf("  Rotação: simples à direita no pivô %d\n", n->chave);
        *p = rotacaoDireita(n);
    } else if (fb > 0) {
        printf("  Caso: esquerda-direita (LR)\n");
        printf("  Rotação: dupla (esquerda em %d, depois direita em %d)\n", filho->chave, n->chave);
        n->esq = rotacaoEsquerda(filho);
        *p = rotacaoDireita(n);
    } else if (fbFilho <= 0) {
        printf("  Caso: direita-direita (RR)\n");
        printf("  Rotação: simples à esquerda no pivô %d\n", n->chave);
        *p = rotacaoEsquerda(n);
    } else {
        printf("  Caso: direita-esquerda (RL)\n");
        printf("  Rotação: dupla (direita em %d, depois esquerda em %d)\n", filho->chave, n->chave);
        n->dir = rotacaoDireita(filho);
        *p = rotacaoEsquerda(n);
    }

    printf("  Árvore depois da rotação:\n");
    mostrarArvore();
    int depois = altura(*p);
    printf("  Altura da subárvore do pivô antes da operação: %d\n", antes);
    printf("  Altura da subárvore do pivô depois da rotação: %d\n", depois);
    if (antes == depois) {
        printf("  A altura voltou ao valor anterior: os ancestrais do pivô não são afetados e o rebalanceamento pode parar aqui.\n");
    } else {
        printf("  A altura da subárvore mudou: os ancestrais do pivô precisam ser reavaliados.\n");
    }
    printf("\n");
}

void inserirAVL(No **p, int chave) {
    if (*p == NULL) {
        *p = criarNo(chave);
        return;
    }
    if (chave < (*p)->chave) {
        inserirAVL(&(*p)->esq, chave);
    } else if (chave > (*p)->chave) {
        inserirAVL(&(*p)->dir, chave);
    } else {
        return;
    }
    rebalancar(p);
}

void removerAVL(No **p, int chave) {
    if (*p == NULL) {
        return;
    }
    if (chave < (*p)->chave) {
        removerAVL(&(*p)->esq, chave);
    } else if (chave > (*p)->chave) {
        removerAVL(&(*p)->dir, chave);
    } else {
        No *n = *p;
        if (n->esq == NULL && n->dir == NULL) {
            printf("  Nó %d é folha: removido diretamente.\n", chave);
            *p = NULL;
            free(n);
            return;
        } else if (n->esq == NULL || n->dir == NULL) {
            printf("  Nó %d tem um filho: o filho ocupa o seu lugar.\n", chave);
            *p = (n->esq != NULL) ? n->esq : n->dir;
            free(n);
        } else {
            No *sucessor = n->dir;
            while (sucessor->esq != NULL) {
                sucessor = sucessor->esq;
            }
            printf("  Nó %d tem dois filhos: substituído pelo sucessor em ordem (%d).\n", chave, sucessor->chave);
            n->chave = sucessor->chave;
            removerAVL(&n->dir, sucessor->chave);
        }
    }
    rebalancar(p);
}

void inserirPasso(int chave) {
    printf("Inserindo %d\n", chave);
    tirarFoto();
    inserirAVL(&arvore, chave);
}

void removerPasso(int chave) {
    printf("Removendo %d\n", chave);
    tirarFoto();
    removerAVL(&arvore, chave);
}

void legenda() {
    printf("Legenda: árvore desenhada de lado (subárvore direita acima, esquerda abaixo).\n");
    printf("FB = altura(esquerda) - altura(direita).\n\n");
}

void executar(const char *item, int *chaves, int n) {
    printf("==================================================\n");
    printf("Item %s: ", item);
    for (int i = 0; i < n; i++) {
        printf(i == 0 ? "%d" : ", %d", chaves[i]);
    }
    printf("\n\n");
    arvore = NULL;
    for (int i = 0; i < n; i++) {
        inserirPasso(chaves[i]);
    }
    printf("\nÁrvore final:\n");
    mostrarArvore();
    liberar(arvore);
    arvore = NULL;
    printf("\n");
}

int main() {
    legenda();

    int itema[] = {50, 30, 70, 20, 10};
    int itemb[] = {50, 30, 70, 80, 90};
    int itemc[] = {50, 30, 70, 10, 20};
    int itemd[] = {50, 30, 70, 90, 80};

    executar("a)", itema, 5);
    executar("b)", itemb, 5);
    executar("c)", itemc, 5);
    executar("d)", itemd, 5);

    return 0;
}
