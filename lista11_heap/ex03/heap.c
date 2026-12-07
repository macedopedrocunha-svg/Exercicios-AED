#include <stdio.h>
#include <stdlib.h>
#include "heap.h"

int indicePai(int i) {
    return (i - 1) / 2;
}

int indiceEsq(int i) {
    return 2 * i + 1;
}

int indiceDir(int i) {
    return 2 * i + 2;
}

static int melhor(Heap *h, int a, int b) {
    h->comparacoes++;
    return h->tipo == MAX_HEAP ? a > b : a < b;
}

static void trocar(Heap *h, int i, int j) {
    int aux = h->v[i];
    h->v[i] = h->v[j];
    h->v[j] = aux;
    h->trocas++;
}

Heap *criaHeap(int cap, int tipo) {
    Heap *h = (Heap *)malloc(sizeof(Heap));
    if (h == NULL) {
        return NULL;
    }
    h->v = (int *)malloc(sizeof(int) * cap);
    if (h->v == NULL) {
        free(h);
        return NULL;
    }
    h->n = 0;
    h->cap = cap;
    h->tipo = tipo;
    h->modo = 0;
    h->trocas = 0;
    h->comparacoes = 0;
    return h;
}

Heap *criaHeapDeVetor(int *v, int n, int tipo) {
    int i;
    Heap *h = criaHeap(n + 16, tipo);
    if (h == NULL) {
        return NULL;
    }
    for (i = 0; i < n; i++) {
        h->v[i] = v[i];
    }
    h->n = n;
    return h;
}

void definirModo(Heap *h, int modo) {
    h->modo = modo;
}

int heapVazio(Heap *h) {
    return h->n == 0;
}

void imprimirVetorBruto(int *v, int n) {
    int i;
    printf("[");
    for (i = 0; i < n; i++) {
        printf("%d", v[i]);
        if (i < n - 1) {
            printf(", ");
        }
    }
    printf("]");
}

void imprimirVetor(Heap *h) {
    imprimirVetorBruto(h->v, h->n);
}

static void imprimirRec(Heap *h, int i, int nivel) {
    int k;
    if (i >= h->n) {
        return;
    }
    imprimirRec(h, indiceDir(i), nivel + 1);
    printf("    ");
    for (k = 0; k < nivel; k++) {
        printf("        ");
    }
    printf("%d (pos %d)\n", h->v[i], i + 1);
    imprimirRec(h, indiceEsq(i), nivel + 1);
}

void imprimirArvore(Heap *h) {
    if (h->n == 0) {
        printf("    (heap vazio)\n");
        return;
    }
    imprimirRec(h, 0, 0);
}

static void subir(Heap *h, int i) {
    while (i > 0) {
        int p = indicePai(i);
        int vence;
        if (h->modo == 1) {
            printf("    compara %d (posição %d) com o pai %d (posição %d): ", h->v[i], i + 1, h->v[p], p + 1);
        }
        vence = melhor(h, h->v[i], h->v[p]);
        if (!vence) {
            if (h->modo == 1) {
                printf("não troca\n");
            }
            return;
        }
        if (h->modo == 1) {
            printf("troca\n");
        }
        trocar(h, i, p);
        i = p;
        if (h->modo == 1) {
            printf("      vetor: ");
            imprimirVetor(h);
            printf("\n");
        }
    }
    if (h->modo == 1) {
        printf("    chegou à raiz\n");
    }
}

static void descer(Heap *h, int i) {
    while (1) {
        int esq = indiceEsq(i);
        int dir = indiceDir(i);
        int maior = i;
        if (esq >= h->n) {
            if (h->modo == 1) {
                printf("    posição %d (%d) é folha\n", i + 1, h->v[i]);
            }
            return;
        }
        if (h->modo == 1) {
            if (dir < h->n) {
                printf("    posição %d (%d): filhos esq = %d (posição %d), dir = %d (posição %d)\n",
                       i + 1, h->v[i], h->v[esq], esq + 1, h->v[dir], dir + 1);
            } else {
                printf("    posição %d (%d): filho esq = %d (posição %d), sem filho dir\n",
                       i + 1, h->v[i], h->v[esq], esq + 1);
            }
        }
        if (esq < h->n && melhor(h, h->v[esq], h->v[maior])) maior = esq;
        if (dir < h->n && melhor(h, h->v[dir], h->v[maior])) maior = dir;
        if (maior == i) {
            if (h->modo == 1) {
                printf("      nenhum filho tem prioridade maior: não troca\n");
            }
            return;
        }
        if (h->modo == 1) {
            printf("      troca com a posição %d (%d)\n", maior + 1, h->v[maior]);
        }
        trocar(h, i, maior);
        i = maior;
        if (h->modo == 1) {
            printf("      vetor: ");
            imprimirVetor(h);
            printf("\n");
        }
    }
}

int inserir(Heap *h, int valor) {
    if (h->n == h->cap) {
        return 0;
    }
    h->v[h->n] = valor;
    h->n++;
    if (h->modo == 1) {
        printf("Inserir %d na posição %d\n", valor, h->n);
        printf("  vetor: ");
        imprimirVetor(h);
        printf("\n");
    }
    subir(h, h->n - 1);
    if (h->modo == 1) {
        printf("  vetor final: ");
        imprimirVetor(h);
        printf("\n");
    }
    return 1;
}

int removerRaiz(Heap *h, int *valor) {
    if (h->n == 0) {
        return 0;
    }
    *valor = h->v[0];
    if (h->modo == 1) {
        printf("Remover a raiz: devolve %d; o último elemento %d (posição %d) vai para a raiz\n",
               h->v[0], h->v[h->n - 1], h->n);
    }
    h->v[0] = h->v[h->n - 1];
    h->n--;
    if (h->modo == 1) {
        printf("  vetor: ");
        imprimirVetor(h);
        printf("\n");
    }
    if (h->n > 0) {
        descer(h, 0);
    }
    if (h->modo == 1) {
        printf("  vetor final: ");
        imprimirVetor(h);
        printf("\n");
    }
    return 1;
}

int verificarVetor(int *v, int n, int tipo, int *iPai, int *iFilho) {
    int i;
    for (i = 1; i < n; i++) {
        int p = indicePai(i);
        int viola = tipo == MAX_HEAP ? v[i] > v[p] : v[i] < v[p];
        if (viola) {
            *iPai = p;
            *iFilho = i;
            return 0;
        }
    }
    return 1;
}

void liberaHeap(Heap *h) {
    free(h->v);
    free(h);
}
