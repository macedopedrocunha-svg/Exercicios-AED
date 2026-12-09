#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mergesort_trace.h"

static int passo;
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

static int intercala(int *a, int *aux, int ini, int meio, int fim)
{
    int i = ini, j = meio + 1, k, comp = 0;
    memcpy(aux + ini, a + ini, (fim - ini + 1) * sizeof(int));
    for (k = ini; k <= fim; k++) {
        if (i > meio)
            a[k] = aux[j++];
        else if (j > fim)
            a[k] = aux[i++];
        else {
            comp++;
            if (aux[j] < aux[i])
                a[k] = aux[j++];
            else
                a[k] = aux[i++];
        }
    }
    return comp;
}

static int ms(int *a, int *aux, int ini, int fim, int nivel)
{
    int meio, comp, total = 0;
    if (ini >= fim)
        return 0;
    meio = ini + (fim - ini) / 2;
    recuo(nivel);
    printf("%d. dividir ", ++passo);
    imprime(a, ini, fim);
    printf(" em ");
    imprime(a, ini, meio);
    printf(" e ");
    imprime(a, meio + 1, fim);
    printf("\n");
    total += ms(a, aux, ini, meio, nivel + 1);
    total += ms(a, aux, meio + 1, fim, nivel + 1);
    recuo(nivel);
    printf("%d. intercalar ", ++passo);
    imprime(a, ini, meio);
    printf(" e ");
    imprime(a, meio + 1, fim);
    comp = intercala(a, aux, ini, meio, fim);
    printf(" -> ");
    imprime(a, ini, fim);
    printf(" | comparacoes: %d | A = ", comp);
    imprime(a, 0, tam - 1);
    printf("\n");
    return total + comp;
}

int merge_sort_trace(int *a, int n)
{
    int *aux = malloc(n * sizeof(int)), total;
    passo = 0;
    tam = n;
    total = ms(a, aux, 0, n - 1, 0);
    free(aux);
    return total;
}
