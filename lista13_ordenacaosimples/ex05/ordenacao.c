#include <stdio.h>
#include "ordenacao.h"

void iniciarEstat(Estat *e, int modo) {
    int i;
    e->comparacoes = 0;
    e->trocas = 0;
    e->deslocamentos = 0;
    e->modo = modo;
    e->qtdSnap = 0;
    e->n = 0;
    for (i = 0; i < MAX_SNAP; i++) {
        e->compPasso[i] = 0;
        e->trocPasso[i] = 0;
        e->deslPasso[i] = 0;
        e->minIdx[i] = -1;
    }
}

void imprimirVetor(int *v, int n) {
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

void imprimirLinha(int *v, int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d", v[i]);
        if (i < n - 1) {
            printf(" ");
        }
    }
    printf("\n");
}

int estaOrdenado(int *v, int n) {
    int i;
    for (i = 1; i < n; i++) {
        if (v[i - 1] > v[i]) {
            return 0;
        }
    }
    return 1;
}

static void fimIteracao(Estat *e, int *v, int n, long c0, long t0, long d0) {
    int k;
    if (e->qtdSnap >= MAX_SNAP || n > MAX_N) {
        return;
    }
    for (k = 0; k < n; k++) {
        e->snap[e->qtdSnap][k] = v[k];
    }
    e->compPasso[e->qtdSnap] = e->comparacoes - c0;
    e->trocPasso[e->qtdSnap] = e->trocas - t0;
    e->deslPasso[e->qtdSnap] = e->deslocamentos - d0;
    e->n = n;
    e->qtdSnap++;
}

void bubbleSortIngenuo(int *v, int n, Estat *e) {
    int i;
    int j;
    int aux;
    for (i = 0; i < n - 1; i++) {
        long c0 = e->comparacoes;
        long t0 = e->trocas;
        long d0 = e->deslocamentos;
        for (j = 0; j < n - 1; j++) {
            e->comparacoes++;
            if (v[j] > v[j + 1]) {
                aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
                e->trocas++;
            }
        }
        fimIteracao(e, v, n, c0, t0, d0);
    }
}

void bubbleSort(int *v, int n, Estat *e) {
    int i;
    int j;
    int aux;
    for (i = 0; i < n - 1; i++) {
        long c0 = e->comparacoes;
        long t0 = e->trocas;
        long d0 = e->deslocamentos;
        for (j = 0; j < n - 1 - i; j++) {
            e->comparacoes++;
            if (v[j] > v[j + 1]) {
                aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
                e->trocas++;
            }
        }
        fimIteracao(e, v, n, c0, t0, d0);
        if (e->modo == 1) {
            printf("Passada %d: ", i + 1);
            imprimirVetor(v, n);
            printf("  comparações: %ld, trocas: %ld\n", e->comparacoes - c0, e->trocas - t0);
        }
    }
}

void bubbleSortFlag(int *v, int n, Estat *e) {
    int i;
    int j;
    int aux;
    int trocou;
    for (i = 0; i < n - 1; i++) {
        long c0 = e->comparacoes;
        long t0 = e->trocas;
        long d0 = e->deslocamentos;
        trocou = 0;
        for (j = 0; j < n - 1 - i; j++) {
            e->comparacoes++;
            if (v[j] > v[j + 1]) {
                aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
                e->trocas++;
                trocou = 1;
            }
        }
        fimIteracao(e, v, n, c0, t0, d0);
        if (e->modo == 1) {
            printf("Passada %d: ", i + 1);
            imprimirVetor(v, n);
            printf("  comparações: %ld, trocas: %ld\n", e->comparacoes - c0, e->trocas - t0);
        }
        if (!trocou) {
            break;
        }
    }
}

void selectionSort(int *v, int n, Estat *e) {
    int i;
    int j;
    int min;
    int aux;
    for (i = 0; i < n - 1; i++) {
        long c0 = e->comparacoes;
        long t0 = e->trocas;
        long d0 = e->deslocamentos;
        min = i;
        for (j = i + 1; j < n; j++) {
            e->comparacoes++;
            if (v[j] < v[min]) {
                min = j;
            }
        }
        if (e->qtdSnap < MAX_SNAP) {
            e->minIdx[e->qtdSnap] = min;
        }
        aux = v[i];
        v[i] = v[min];
        v[min] = aux;
        e->trocas++;
        fimIteracao(e, v, n, c0, t0, d0);
        if (e->modo == 1) {
            printf("i = %d: min = %d (valor %d)", i, min, v[i]);
            if (min == i) {
                printf(", troca com ele mesmo");
            }
            printf("  vetor após a troca: ");
            imprimirVetor(v, n);
            printf("  comparações: %ld\n", e->comparacoes - c0);
        }
    }
}

void insertionSort(int *v, int n, Estat *e) {
    int i;
    int j;
    int x;
    int movidos[MAX_N];
    int qm;
    for (j = 1; j < n; j++) {
        long c0 = e->comparacoes;
        long t0 = e->trocas;
        long d0 = e->deslocamentos;
        x = v[j];
        i = j - 1;
        qm = 0;
        while (i >= 0) {
            e->comparacoes++;
            if (v[i] <= x) {
                break;
            }
            if (qm < MAX_N) {
                movidos[qm] = v[i];
                qm++;
            }
            v[i + 1] = v[i];
            e->deslocamentos++;
            i--;
        }
        v[i + 1] = x;
        fimIteracao(e, v, n, c0, t0, d0);
        if (e->modo == 1) {
            int k;
            printf("j = %d: x = %d, deslocados: ", j, x);
            if (qm == 0) {
                printf("nenhum");
            }
            for (k = 0; k < qm; k++) {
                printf("%d ", movidos[k]);
            }
            printf(" vetor: ");
            imprimirVetor(v, n);
            printf("  comparações: %ld, deslocamentos: %ld\n", e->comparacoes - c0, e->deslocamentos - d0);
        }
    }
}

static void imprimirGrupos(int *v, int n, int h) {
    int r;
    int k;
    for (r = 0; r < h && r < n; r++) {
        printf("    grupo %d, posições (", r);
        for (k = r; k < n; k += h) {
            printf("%d", k);
            if (k + h < n) {
                printf(", ");
            }
        }
        printf("), valores [");
        for (k = r; k < n; k += h) {
            printf("%d", v[k]);
            if (k + h < n) {
                printf(", ");
            }
        }
        printf("]\n");
    }
}

void shellSort(int *v, int n, Estat *e) {
    int h;
    int i;
    int j;
    int x;
    for (h = n / 2; h > 0; h = h / 2) {
        long c0 = e->comparacoes;
        long t0 = e->trocas;
        long d0 = e->deslocamentos;
        if (e->modo == 1) {
            printf("h = %d\n  grupos antes de ordenar:\n", h);
            imprimirGrupos(v, n, h);
        }
        for (i = h; i < n; i++) {
            x = v[i];
            j = i;
            while (j >= h) {
                e->comparacoes++;
                if (v[j - h] <= x) {
                    break;
                }
                v[j] = v[j - h];
                e->deslocamentos++;
                j -= h;
            }
            v[j] = x;
        }
        fimIteracao(e, v, n, c0, t0, d0);
        if (e->modo == 1) {
            printf("  grupos depois de ordenados entre si:\n");
            imprimirGrupos(v, n, h);
            printf("  vetor ao final da etapa: ");
            imprimirVetor(v, n);
            printf("  comparações: %ld, deslocamentos: %ld\n\n", e->comparacoes - c0, e->deslocamentos - d0);
        }
    }
}

void inserirOrdenado(int *v, int *n, int x, Estat *e) {
    int i = *n - 1;
    while (i >= 0) {
        e->comparacoes++;
        if (v[i] <= x) {
            break;
        }
        v[i + 1] = v[i];
        e->deslocamentos++;
        i--;
    }
    v[i + 1] = x;
    (*n)++;
}
