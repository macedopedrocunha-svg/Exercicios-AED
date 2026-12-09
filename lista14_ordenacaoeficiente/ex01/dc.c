#include <stdlib.h>
#include <string.h>
#include "dc.h"

static void intercala(int *a, int *aux, int ini, int meio, int fim, Custo *c)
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
    c->combinar += fim - ini + 1;
}

static void ms(int *a, int *aux, int ini, int fim, Custo *c)
{
    int meio;
    if (ini >= fim)
        return;
    c->chamadas++;
    meio = ini + (fim - ini) / 2;
    c->dividir++;
    ms(a, aux, ini, meio, c);
    ms(a, aux, meio + 1, fim, c);
    intercala(a, aux, ini, meio, fim, c);
}

Custo merge_sort_custo(int *v, int n)
{
    Custo c = {0, 0, 0};
    int *aux = malloc(n * sizeof(int));
    ms(v, aux, 0, n - 1, &c);
    free(aux);
    return c;
}

static int particiona(int *a, int ini, int fim, Custo *c)
{
    int pivo = a[ini], esq = ini + 1, dir = fim, t;
    while (esq <= dir) {
        while (esq <= dir) {
            c->dividir++;
            if (a[esq] <= pivo)
                esq++;
            else
                break;
        }
        while (esq <= dir) {
            c->dividir++;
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

static void qs(int *a, int ini, int fim, Custo *c)
{
    int p;
    if (ini >= fim)
        return;
    c->chamadas++;
    p = particiona(a, ini, fim, c);
    qs(a, ini, p - 1, c);
    qs(a, p + 1, fim, c);
}

Custo quick_sort_custo(int *v, int n)
{
    Custo c = {0, 0, 0};
    qs(v, 0, n - 1, &c);
    return c;
}

int busca_binaria_passos(const int *v, int n, int x)
{
    int ini = 0, fim = n - 1, meio, passos = 0;
    while (ini <= fim) {
        meio = ini + (fim - ini) / 2;
        passos++;
        if (v[meio] == x)
            return passos;
        if (v[meio] < x)
            ini = meio + 1;
        else
            fim = meio - 1;
    }
    return passos;
}
