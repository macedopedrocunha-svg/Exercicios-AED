#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "item.h"

static void intercala(Item *a, Item *aux, int ini, int meio, int fim, int estavel)
{
    int i = ini, j = meio + 1, k, desce_direita;
    memcpy(aux + ini, a + ini, (fim - ini + 1) * sizeof(Item));
    for (k = ini; k <= fim; k++) {
        if (i > meio)
            a[k] = aux[j++];
        else if (j > fim)
            a[k] = aux[i++];
        else {
            if (estavel)
                desce_direita = aux[j].chave < aux[i].chave;
            else
                desce_direita = aux[j].chave <= aux[i].chave;
            if (desce_direita)
                a[k] = aux[j++];
            else
                a[k] = aux[i++];
        }
    }
}

static void ms(Item *a, Item *aux, int ini, int fim, int estavel)
{
    int meio;
    if (ini >= fim)
        return;
    meio = ini + (fim - ini) / 2;
    ms(a, aux, ini, meio, estavel);
    ms(a, aux, meio + 1, fim, estavel);
    intercala(a, aux, ini, meio, fim, estavel);
}

void merge_sort_itens(Item *v, int n, int estavel)
{
    Item *aux = malloc(n * sizeof(Item));
    ms(v, aux, 0, n - 1, estavel);
    free(aux);
}

static int particiona(Item *a, int ini, int fim)
{
    int pivo = a[ini].chave, esq = ini + 1, dir = fim;
    Item t;
    while (esq <= dir) {
        while (esq <= dir && a[esq].chave <= pivo)
            esq++;
        while (esq <= dir && a[dir].chave > pivo)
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

static void qs(Item *a, int ini, int fim)
{
    int p;
    if (ini >= fim)
        return;
    p = particiona(a, ini, fim);
    qs(a, ini, p - 1);
    qs(a, p + 1, fim);
}

void quick_sort_itens(Item *v, int n)
{
    qs(v, 0, n - 1);
}

void imprime_itens(const Item *v, int n)
{
    int i;
    for (i = 0; i < n; i++)
        printf("(%d,%c) ", v[i].chave, v[i].id);
    printf("\n");
}
