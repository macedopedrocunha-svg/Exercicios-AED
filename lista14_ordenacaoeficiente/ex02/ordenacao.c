#include <stdlib.h>
#include <string.h>
#include "ordenacao.h"

static void intercala(int *a, int *aux, int ini, int meio, int fim, EstatMerge *e)
{
    int i = ini, j = meio + 1, k;
    memcpy(aux + ini, a + ini, (fim - ini + 1) * sizeof(int));
    for (k = ini; k <= fim; k++) {
        if (i > meio)
            a[k] = aux[j++];
        else if (j > fim)
            a[k] = aux[i++];
        else {
            e->comparacoes++;
            if (aux[j] < aux[i])
                a[k] = aux[j++];
            else
                a[k] = aux[i++];
        }
    }
}

static void ms(int *a, int *aux, int ini, int fim, int nivel, EstatMerge *e)
{
    int meio;
    if (ini >= fim)
        return;
    meio = ini + (fim - ini) / 2;
    ms(a, aux, ini, meio, nivel + 1, e);
    ms(a, aux, meio + 1, fim, nivel + 1, e);
    intercala(a, aux, ini, meio, fim, e);
    e->intercalacoes[nivel]++;
    e->elementos[nivel] += fim - ini + 1;
    if (nivel + 1 > e->niveis)
        e->niveis = nivel + 1;
}

EstatMerge merge_sort_niveis(int *v, int n)
{
    EstatMerge e;
    int *aux = malloc(n * sizeof(int));
    memset(&e, 0, sizeof(e));
    ms(v, aux, 0, n - 1, 0, &e);
    free(aux);
    return e;
}

static long comp;

static void troca(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

static void mediana3(int *a, int ini, int fim)
{
    int meio = ini + (fim - ini) / 2, m;
    int x = a[ini], y = a[meio], z = a[fim];
    if ((x <= y && y <= z) || (z <= y && y <= x))
        m = meio;
    else if ((y <= x && x <= z) || (z <= x && x <= y))
        m = ini;
    else
        m = fim;
    troca(&a[ini], &a[m]);
}

static int particiona(int *a, int ini, int fim)
{
    int pivo = a[ini], esq = ini + 1, dir = fim;
    while (esq <= dir) {
        while (esq <= dir) {
            comp++;
            if (a[esq] <= pivo)
                esq++;
            else
                break;
        }
        while (esq <= dir) {
            comp++;
            if (a[dir] > pivo)
                dir--;
            else
                break;
        }
        if (esq < dir) {
            troca(&a[esq], &a[dir]);
            esq++;
            dir--;
        }
    }
    troca(&a[ini], &a[dir]);
    return dir;
}

static void qs(int *a, int ini, int fim, EstrategiaPivo e)
{
    int p;
    if (ini >= fim)
        return;
    if (e == PIVO_MEDIANA3)
        mediana3(a, ini, fim);
    p = particiona(a, ini, fim);
    qs(a, ini, p - 1, e);
    qs(a, p + 1, fim, e);
}

long quick_sort_comparacoes(int *v, int n, EstrategiaPivo e)
{
    comp = 0;
    qs(v, 0, n - 1, e);
    return comp;
}
