#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "quicksort_trace.h"

static int tam;

static void imprime(const int *a, int ini, int fim)
{
    int i;
    printf("[");
    for (i = ini; i <= fim; i++)
        printf("%d%s", a[i], i < fim ? " " : "");
    printf("]");
}

static void recuo(int nivel)
{
    int i;
    for (i = 0; i < nivel; i++)
        printf("    ");
}

static int particiona(int *a, int ini, int fim, int *comp)
{
    int pivo = a[ini], esq = ini + 1, dir = fim, t;
    *comp = 0;
    while (esq <= dir) {
        while (esq <= dir) {
            (*comp)++;
            if (a[esq] <= pivo)
                esq++;
            else
                break;
        }
        while (esq <= dir) {
            (*comp)++;
            if (a[dir] > pivo)
                dir--;
            else
                break;
        }
        if (esq < dir) {
            t = a[esq];
            a[esq] = a[dir];
            a[dir] = t;
            esq++;
            dir--;
        }
    }
    t = a[ini];
    a[ini] = a[dir];
    a[dir] = t;
    return dir;
}

static int qs_trace(int *a, int ini, int fim, int nivel, int *total)
{
    int p, pivo, comp, he, hd;
    if (ini > fim)
        return 0;
    recuo(nivel);
    if (ini == fim) {
        printf("trecho [%d..%d] = ", ini, fim);
        imprime(a, ini, fim);
        printf(" -> um elemento, sem Partition\n");
        return 1;
    }
    printf("Partition(%d,%d) trecho ", ini, fim);
    imprime(a, ini, fim);
    pivo = a[ini];
    p = particiona(a, ini, fim, &comp);
    *total += comp;
    printf(" pivo=%d posicao final=%d comparacoes=%d A=", pivo, p, comp);
    imprime(a, 0, tam - 1);
    printf("\n");
    he = qs_trace(a, ini, p - 1, nivel + 1, total);
    hd = qs_trace(a, p + 1, fim, nivel + 1, total);
    return 1 + (he > hd ? he : hd);
}

int quick_sort_trace(int *a, int n, int *altura)
{
    int total = 0;
    tam = n;
    *altura = qs_trace(a, 0, n - 1, 0, &total);
    return total;
}

static int qs_simples(int *a, int ini, int fim)
{
    int p, comp, total;
    if (ini >= fim)
        return 0;
    p = particiona(a, ini, fim, &comp);
    total = comp;
    total += qs_simples(a, ini, p - 1);
    total += qs_simples(a, p + 1, fim);
    return total;
}

int quick_sort_contagem(int *v, int n)
{
    return qs_simples(v, 0, n - 1);
}

static int ms_simples(int *a, int *aux, int ini, int fim)
{
    int meio, i, j, k, total;
    if (ini >= fim)
        return 0;
    meio = ini + (fim - ini) / 2;
    total = ms_simples(a, aux, ini, meio);
    total += ms_simples(a, aux, meio + 1, fim);
    memcpy(aux + ini, a + ini, (fim - ini + 1) * sizeof(int));
    i = ini;
    j = meio + 1;
    for (k = ini; k <= fim; k++) {
        if (i > meio)
            a[k] = aux[j++];
        else if (j > fim)
            a[k] = aux[i++];
        else {
            total++;
            if (aux[j] < aux[i])
                a[k] = aux[j++];
            else
                a[k] = aux[i++];
        }
    }
    return total;
}

int merge_sort_contagem(int *v, int n)
{
    int *aux = malloc(n * sizeof(int)), total;
    total = ms_simples(v, aux, 0, n - 1);
    free(aux);
    return total;
}
