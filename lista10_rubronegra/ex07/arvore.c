#include <stdio.h>
#include <stdlib.h>
#include "arvore.h"

static const char *nomeCor(Cor cor) {
    return cor == PRETO ? "preto" : "vermelho";
}

static const char *nm(Arvore *a, Nodo *n, char *buf) {
    if (n == a->nil) {
        sprintf(buf, "NIL");
    } else {
        sprintf(buf, "%d(%s)", n->info.chave, nomeCor(n->cor));
    }
    return buf;
}

Arvore *criaArvore() {
    Arvore *a = (Arvore *)malloc(sizeof(Arvore));
    if (a == NULL) {
        return NULL;
    }
    a->nil = (Nodo *)malloc(sizeof(Nodo));
    if (a->nil == NULL) {
        free(a);
        return NULL;
    }
    a->nil->info.chave = 0;
    a->nil->cor = PRETO;
    a->nil->esq = a->nil;
    a->nil->dir = a->nil;
    a->nil->pai = a->nil;
    a->raiz = a->nil;
    a->modo = 0;
    a->rotacoes = 0;
    a->recoloracoes = 0;
    a->casoFinal = 0;
    a->subiu = 0;
    return a;
}

void definirModo(Arvore *arvore, int modo) {
    arvore->modo = modo;
}

int arvoreVazia(Arvore *arvore) {
    return arvore->raiz == arvore->nil;
}

static void imprimirRec(Arvore *a, Nodo *n, int nivel, Nodo **nos, const char **rot, int qtd) {
    int i;
    if (n == a->nil) {
        return;
    }
    imprimirRec(a, n->dir, nivel + 1, nos, rot, qtd);
    printf("    ");
    for (i = 0; i < nivel; i++) {
        printf("        ");
    }
    printf("%d (%s)", n->info.chave, nomeCor(n->cor));
    for (i = 0; i < qtd; i++) {
        if (nos[i] == n) {
            printf("  <- %s", rot[i]);
        }
    }
    printf("\n");
    imprimirRec(a, n->esq, nivel + 1, nos, rot, qtd);
}

void imprimirArvoreMarcada(Arvore *arvore, Nodo **nos, const char **rotulos, int qtd) {
    if (arvore->raiz == arvore->nil) {
        printf("    (árvore vazia)\n");
        return;
    }
    imprimirRec(arvore, arvore->raiz, 0, nos, rotulos, qtd);
}

void imprimirArvore(Arvore *arvore) {
    imprimirArvoreMarcada(arvore, NULL, NULL, 0);
}

static void emOrdemRec(Arvore *a, Nodo *n) {
    if (n == a->nil) {
        return;
    }
    emOrdemRec(a, n->esq);
    printf("%d(%s) ", n->info.chave, nomeCor(n->cor));
    emOrdemRec(a, n->dir);
}

void imprimirEmOrdem(Arvore *arvore) {
    emOrdemRec(arvore, arvore->raiz);
    printf("\n");
}

static void mostrar(Arvore *a, const char *titulo, Nodo **nos, const char **rot, int qtd) {
    if (a->modo != 1) {
        return;
    }
    printf("  %s:\n", titulo);
    imprimirArvoreMarcada(a, nos, rot, qtd);
    printf("\n");
}

static void pintar(Arvore *a, Nodo *n, Cor cor) {
    if (n == a->nil || n->cor == cor) {
        return;
    }
    if (a->modo == 1) {
        printf("    recolorir %d: %s -> %s\n", n->info.chave, nomeCor(n->cor), nomeCor(cor));
    }
    n->cor = cor;
    a->recoloracoes++;
}

static void rotacionarEsq(Arvore *a, Nodo *x) {
    Nodo *y = x->dir;
    if (a->modo != 0) {
        printf("    rotação à esquerda em %d\n", x->info.chave);
    }
    x->dir = y->esq;
    if (y->esq != a->nil) {
        y->esq->pai = x;
    }
    y->pai = x->pai;
    if (x->pai == a->nil) {
        a->raiz = y;
    } else if (x == x->pai->esq) {
        x->pai->esq = y;
    } else {
        x->pai->dir = y;
    }
    y->esq = x;
    x->pai = y;
    a->rotacoes++;
    if (a->modo == 2) {
        imprimirArvore(a);
        printf("\n");
    }
}

static void rotacionarDir(Arvore *a, Nodo *x) {
    Nodo *y = x->esq;
    if (a->modo != 0) {
        printf("    rotação à direita em %d\n", x->info.chave);
    }
    x->esq = y->dir;
    if (y->dir != a->nil) {
        y->dir->pai = x;
    }
    y->pai = x->pai;
    if (x->pai == a->nil) {
        a->raiz = y;
    } else if (x == x->pai->dir) {
        x->pai->dir = y;
    } else {
        x->pai->esq = y;
    }
    y->dir = x;
    x->pai = y;
    a->rotacoes++;
    if (a->modo == 2) {
        imprimirArvore(a);
        printf("\n");
    }
}

static void corrigirInsercao(Arvore *a, Nodo *x) {
    char b1[40], b2[40], b3[40], b4[40];
    if (a->modo == 1) {
        if (x->pai == a->nil) {
            printf("  x é a raiz: basta pintá-la de preto\n");
        } else if (x->pai->cor == PRETO) {
            printf("  P é preto: nenhuma correção necessária\n");
        }
    }
    while (x->pai->cor == VERMELHO) {
        Nodo *p = x->pai;
        Nodo *av = p->pai;
        int esquerda = (p == av->esq);
        Nodo *t = esquerda ? av->dir : av->esq;
        if (a->modo == 1) {
            printf("  x=%s P=%s A=%s T=%s\n", nm(a, x, b1), nm(a, p, b2), nm(a, av, b3), nm(a, t, b4));
        }
        if (t->cor == VERMELHO) {
            if (a->modo == 1) {
                printf("  Caso 1: tio vermelho -> P e T ficam pretos, A fica vermelho, x passa a ser A\n");
            }
            pintar(a, p, PRETO);
            pintar(a, t, PRETO);
            pintar(a, av, VERMELHO);
            a->casoFinal = 1;
            a->subiu++;
            Nodo *nos1[] = {av};
            const char *rot1[] = {"novo x"};
            mostrar(a, "Árvore após o caso 1", nos1, rot1, 1);
            x = av;
        } else {
            if (esquerda) {
                if (x == p->dir) {
                    if (a->modo == 1) {
                        printf("  Caso 2: tio preto e x é filho interno (triângulo) -> rotação em P, x passa a ser P\n");
                    }
                    x = p;
                    rotacionarEsq(a, x);
                    p = x->pai;
                    a->casoFinal = 2;
                    Nodo *nos2[] = {x, p, av};
                    const char *rot2[] = {"x", "P", "A"};
                    mostrar(a, "Árvore após o caso 2", nos2, rot2, 3);
                }
                if (a->modo == 1) {
                    printf("  Caso 3: tio preto e x é filho externo (linha) -> P fica preto, A fica vermelho, rotação em A\n");
                }
                pintar(a, p, PRETO);
                pintar(a, av, VERMELHO);
                rotacionarDir(a, av);
            } else {
                if (x == p->esq) {
                    if (a->modo == 1) {
                        printf("  Caso 2: tio preto e x é filho interno (triângulo) -> rotação em P, x passa a ser P\n");
                    }
                    x = p;
                    rotacionarDir(a, x);
                    p = x->pai;
                    a->casoFinal = 2;
                    Nodo *nos2[] = {x, p, av};
                    const char *rot2[] = {"x", "P", "A"};
                    mostrar(a, "Árvore após o caso 2", nos2, rot2, 3);
                }
                if (a->modo == 1) {
                    printf("  Caso 3: tio preto e x é filho externo (linha) -> P fica preto, A fica vermelho, rotação em A\n");
                }
                pintar(a, p, PRETO);
                pintar(a, av, VERMELHO);
                rotacionarEsq(a, av);
            }
            a->casoFinal = 3;
            mostrar(a, "Árvore após o caso 3", NULL, NULL, 0);
        }
    }
    if (a->raiz->cor == VERMELHO) {
        if (a->modo == 1) {
            printf("  Raiz vermelha: pintar de preto\n");
        }
        pintar(a, a->raiz, PRETO);
    }
}

void inserir(Arvore *arvore, int chave) {
    Nodo *y = arvore->nil;
    Nodo *x = arvore->raiz;
    Nodo *z;
    while (x != arvore->nil) {
        y = x;
        if (chave == x->info.chave) {
            return;
        }
        x = chave < x->info.chave ? x->esq : x->dir;
    }
    z = (Nodo *)malloc(sizeof(Nodo));
    if (z == NULL) {
        return;
    }
    z->info.chave = chave;
    z->cor = VERMELHO;
    z->esq = arvore->nil;
    z->dir = arvore->nil;
    z->pai = y;
    if (y == arvore->nil) {
        arvore->raiz = z;
    } else if (chave < y->info.chave) {
        y->esq = z;
    } else {
        y->dir = z;
    }
    arvore->casoFinal = 0;
    arvore->subiu = 0;
    if (arvore->modo == 1) {
        Nodo *nos[] = {z};
        const char *rot[] = {"x"};
        printf("Inserir %d\n", chave);
        mostrar(arvore, "Árvore antes da correção (nó novo é vermelho)", nos, rot, 1);
    }
    corrigirInsercao(arvore, z);
    mostrar(arvore, "Árvore resultante", NULL, NULL, 0);
}

static void situacao(Arvore *a, Nodo *x, Nodo *p, Nodo *w, int esquerda) {
    char b1[40], b2[40], b3[40], b4[40], b5[40];
    Nodo *prox = esquerda ? w->esq : w->dir;
    Nodo *dist = esquerda ? w->dir : w->esq;
    printf("  x=%s P=%s w=%s filho próximo=%s filho distante=%s\n",
           nm(a, x, b1), nm(a, p, b2), nm(a, w, b3), nm(a, prox, b4), nm(a, dist, b5));
}

static void corrigirRemocao(Arvore *a, Nodo *x) {
    while (x != a->raiz && x->cor == PRETO) {
        Nodo *p = x->pai;
        int esquerda = (x == p->esq);
        Nodo *w = esquerda ? p->dir : p->esq;
        Nodo *prox;
        Nodo *dist;
        if (a->modo == 1) {
            situacao(a, x, p, w, esquerda);
        }
        if (w->cor == VERMELHO) {
            if (a->modo == 1) {
                printf("  Caso 1: irmão vermelho -> w fica preto, P fica vermelho, rotação em P, novo w\n");
            }
            pintar(a, w, PRETO);
            pintar(a, p, VERMELHO);
            if (esquerda) {
                rotacionarEsq(a, p);
                w = p->dir;
            } else {
                rotacionarDir(a, p);
                w = p->esq;
            }
            a->casoFinal = 1;
            Nodo *nos1[] = {p, w};
            const char *rot1[] = {"P", "novo w"};
            mostrar(a, "Árvore após o caso 1", nos1, rot1, 2);
            if (a->modo == 1) {
                situacao(a, x, p, w, esquerda);
            }
        }
        prox = esquerda ? w->esq : w->dir;
        dist = esquerda ? w->dir : w->esq;
        if (prox->cor == PRETO && dist->cor == PRETO) {
            if (a->modo == 1) {
                printf("  Caso 2: irmão preto com dois filhos pretos -> w fica vermelho, o preto extra sobe: x passa a ser P\n");
            }
            pintar(a, w, VERMELHO);
            x = p;
            a->casoFinal = 2;
            Nodo *nos2[] = {x};
            const char *rot2[] = {"novo x"};
            mostrar(a, "Árvore após o caso 2", nos2, rot2, 1);
        } else {
            if (dist->cor == PRETO) {
                if (a->modo == 1) {
                    printf("  Caso 3: irmão preto, filho próximo vermelho e distante preto -> próximo fica preto, w fica vermelho, rotação em w, novo w\n");
                }
                pintar(a, prox, PRETO);
                pintar(a, w, VERMELHO);
                if (esquerda) {
                    rotacionarDir(a, w);
                    w = p->dir;
                } else {
                    rotacionarEsq(a, w);
                    w = p->esq;
                }
                a->casoFinal = 3;
                Nodo *nos3[] = {p, w};
                const char *rot3[] = {"P", "novo w"};
                mostrar(a, "Árvore após o caso 3", nos3, rot3, 2);
                if (a->modo == 1) {
                    situacao(a, x, p, w, esquerda);
                }
            }
            dist = esquerda ? w->dir : w->esq;
            if (a->modo == 1) {
                printf("  Caso 4: irmão preto com filho distante vermelho -> w recebe a cor de P, P e filho distante ficam pretos, rotação em P\n");
            }
            pintar(a, w, p->cor);
            pintar(a, p, PRETO);
            pintar(a, dist, PRETO);
            if (esquerda) {
                rotacionarEsq(a, p);
            } else {
                rotacionarDir(a, p);
            }
            x = a->raiz;
            a->casoFinal = 4;
            mostrar(a, "Árvore após o caso 4", NULL, NULL, 0);
        }
    }
    if (a->modo == 1) {
        if (x == a->raiz && x != a->nil && x->cor == PRETO) {
            printf("  x chegou à raiz: o preto extra é descartado\n");
        } else if (x != a->nil && x->cor == VERMELHO) {
            printf("  x é vermelho: pintar de preto absorve o preto extra\n");
        }
    }
    pintar(a, x, PRETO);
}

int remover(Arvore *arvore, int chave) {
    Nodo *z = arvore->raiz;
    Nodo *y;
    Nodo *x;
    Cor corY;
    char b1[40];
    while (z != arvore->nil && z->info.chave != chave) {
        z = chave < z->info.chave ? z->esq : z->dir;
    }
    if (z == arvore->nil) {
        return 0;
    }
    y = z;
    if (z->esq != arvore->nil && z->dir != arvore->nil) {
        y = z->dir;
        while (y->esq != arvore->nil) {
            y = y->esq;
        }
    }
    x = (y->esq != arvore->nil) ? y->esq : y->dir;
    arvore->casoFinal = 0;
    arvore->subiu = 0;
    if (arvore->modo == 1) {
        printf("Remover %d\n", chave);
        if (y != z) {
            printf("  %d tem duas subárvores: sucessor em ordem = %d (sua chave é copiada para o nó de %d)\n",
                   z->info.chave, y->info.chave, z->info.chave);
        }
        printf("  Nó que sai fisicamente: %d (%s)\n", y->info.chave, nomeCor(y->cor));
        printf("  x = %s\n", nm(arvore, x, b1));
    }
    corY = y->cor;
    if (y != z) {
        z->info = y->info;
    }
    x->pai = y->pai;
    if (y->pai == arvore->nil) {
        arvore->raiz = x;
    } else if (y == y->pai->esq) {
        y->pai->esq = x;
    } else {
        y->pai->dir = x;
    }
    free(y);
    if (arvore->modo == 1) {
        Nodo *nos[] = {x};
        const char *rot[] = {"x"};
        mostrar(arvore, "Árvore após a remoção física (antes da correção)", nos, rot, 1);
        if (corY == PRETO) {
            printf("  O nó que saiu era preto: correção necessária\n");
        } else {
            printf("  O nó que saiu era vermelho: nenhuma correção necessária\n");
        }
    }
    if (corY == PRETO) {
        corrigirRemocao(arvore, x);
    }
    mostrar(arvore, "Árvore resultante", NULL, NULL, 0);
    return 1;
}

int buscar(Arvore *arvore, int chave, Info *resultado) {
    Nodo *n = arvore->raiz;
    while (n != arvore->nil) {
        if (chave == n->info.chave) {
            if (resultado != NULL) {
                *resultado = n->info;
            }
            return 1;
        }
        n = chave < n->info.chave ? n->esq : n->dir;
    }
    return 0;
}

static int alturaRec(Arvore *a, Nodo *n) {
    int e, d;
    if (n == a->nil) {
        return 0;
    }
    e = alturaRec(a, n->esq);
    d = alturaRec(a, n->dir);
    return 1 + (e > d ? e : d);
}

int altura(Arvore *arvore) {
    return alturaRec(arvore, arvore->raiz);
}

int alturaNegra(Arvore *arvore) {
    int h = 0;
    Nodo *n = arvore->raiz;
    while (n != arvore->nil) {
        if (n->cor == PRETO) {
            h++;
        }
        n = n->esq;
    }
    return h;
}

static int validarRec(Arvore *a, Nodo *n, const int *lo, const int *hi) {
    int e, d;
    if (n == a->nil) {
        return 0;
    }
    if (lo != NULL && n->info.chave <= *lo) {
        return -1;
    }
    if (hi != NULL && n->info.chave >= *hi) {
        return -1;
    }
    if (n->cor == VERMELHO && (n->esq->cor == VERMELHO || n->dir->cor == VERMELHO)) {
        return -1;
    }
    if (n->esq != a->nil && n->esq->pai != n) {
        return -1;
    }
    if (n->dir != a->nil && n->dir->pai != n) {
        return -1;
    }
    e = validarRec(a, n->esq, lo, &n->info.chave);
    d = validarRec(a, n->dir, &n->info.chave, hi);
    if (e < 0 || d < 0 || e != d) {
        return -1;
    }
    return e + (n->cor == PRETO ? 1 : 0);
}

int validar(Arvore *arvore) {
    if (arvore->raiz->cor != PRETO) {
        return 0;
    }
    if (arvore->raiz != arvore->nil && arvore->raiz->pai != arvore->nil) {
        return 0;
    }
    return validarRec(arvore, arvore->raiz, NULL, NULL) >= 0;
}

static void liberaRec(Arvore *a, Nodo *n) {
    if (n == a->nil) {
        return;
    }
    liberaRec(a, n->esq);
    liberaRec(a, n->dir);
    free(n);
}

void liberaArvore(Arvore *arvore) {
    liberaRec(arvore, arvore->raiz);
    free(arvore->nil);
    free(arvore);
}
