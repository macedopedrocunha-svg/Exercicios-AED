#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "saidas.h"

static Saida *destino;
static int tam;

static void anexa(const int *a, int n)
{
    char *p = destino->linha[destino->n];
    int i, off = 0;
    for (i = 0; i < n; i++)
        off += sprintf(p + off, "%s%d", i ? " " : "", a[i]);
    destino->n++;
}

void saida_insertion(const int *v, int n, Saida *s)
{
    int *a = malloc(n * sizeof(int)), i, j, x;
    memcpy(a, v, n * sizeof(int));
    destino = s;
    s->n = 0;
    for (i = 1; i < n; i++) {
        x = a[i];
        j = i - 1;
        while (j >= 0 && a[j] > x) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = x;
        anexa(a, n);
    }
    free(a);
}

static void intercala(int *a, int *aux, int ini, int meio, int fim)
{
    int i = ini, j = meio + 1, k;
    memcpy(aux + ini, a + ini, (fim - ini + 1) * sizeof(int));
    for (k = ini; k <= fim; k++) {
        if (i > meio)
            a[k] = aux[j++];
        else if (j > fim)
            a[k] = aux[i++];
        else if (aux[j] < aux[i])
            a[k] = aux[j++];
        else
            a[k] = aux[i++];
    }
}

static void ms(int *a, int *aux, int ini, int fim)
{
    int meio;
    if (ini >= fim)
        return;
    meio = ini + (fim - ini) / 2;
    ms(a, aux, ini, meio);
    ms(a, aux, meio + 1, fim);
    intercala(a, aux, ini, meio, fim);
    anexa(a, tam);
}

void saida_merge(const int *v, int n, Saida *s)
{
    int *a = malloc(n * sizeof(int)), *aux = malloc(n * sizeof(int));
    memcpy(a, v, n * sizeof(int));
    destino = s;
    s->n = 0;
    tam = n;
    ms(a, aux, 0, n - 1);
    free(a);
    free(aux);
}

static int particiona(int *a, int ini, int fim)
{
    int pivo = a[ini], esq = ini + 1, dir = fim, t;
    while (esq <= dir) {
        while (esq <= dir && a[esq] <= pivo)
            esq++;
        while (esq <= dir && a[dir] > pivo)
            dir--;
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

static void qs(int *a, int ini, int fim)
{
    int p;
    if (ini >= fim)
        return;
    p = particiona(a, ini, fim);
    anexa(a, tam);
    qs(a, ini, p - 1);
    qs(a, p + 1, fim);
}

void saida_quick(const int *v, int n, Saida *s)
{
    int *a = malloc(n * sizeof(int));
    memcpy(a, v, n * sizeof(int));
    destino = s;
    s->n = 0;
    tam = n;
    qs(a, 0, n - 1);
    free(a);
}

int saida_confere(const Saida *s, const char *const *esperado, int n)
{
    int i;
    if (s->n != n)
        return 0;
    for (i = 0; i < n; i++)
        if (strcmp(s->linha[i], esperado[i]) != 0)
            return 0;
    return 1;
}
