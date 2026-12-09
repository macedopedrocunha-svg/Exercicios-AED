#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "intercalacao.h"

void imprime_vetor(const int *a, int ini, int fim)
{
    int i;
    printf("[");
    for (i = ini; i <= fim; i++)
        printf("%d%s", a[i], i < fim ? ", " : "");
    printf("]");
}

int merge_trace(int *a, int ini, int meio, int fim)
{
    int *aux = malloc((fim + 1) * sizeof(int));
    int i = ini, j = meio + 1, k, comp = 0;
    char esq[32], dir[32], copiado[32];

    memcpy(aux + ini, a + ini, (fim - ini + 1) * sizeof(int));
    printf("aux = ");
    imprime_vetor(aux, ini, fim);
    printf("\n\n");
    printf("%-4s %-18s %-18s %-14s %s\n", "k", "aux[i]", "aux[j]", "copiado", "A");

    for (k = ini; k <= fim; k++) {
        if (i > meio) {
            snprintf(esq, sizeof(esq), "acabou");
            snprintf(dir, sizeof(dir), "aux[%d]=%d", j, aux[j]);
            snprintf(copiado, sizeof(copiado), "A[%d]=%d", k, aux[j]);
            a[k] = aux[j++];
        } else if (j > fim) {
            snprintf(esq, sizeof(esq), "aux[%d]=%d", i, aux[i]);
            snprintf(dir, sizeof(dir), "acabou");
            snprintf(copiado, sizeof(copiado), "A[%d]=%d", k, aux[i]);
            a[k] = aux[i++];
        } else {
            comp++;
            snprintf(esq, sizeof(esq), "aux[%d]=%d", i, aux[i]);
            snprintf(dir, sizeof(dir), "aux[%d]=%d", j, aux[j]);
            if (aux[j] < aux[i]) {
                snprintf(copiado, sizeof(copiado), "A[%d]=%d", k, aux[j]);
                a[k] = aux[j++];
            } else {
                snprintf(copiado, sizeof(copiado), "A[%d]=%d", k, aux[i]);
                a[k] = aux[i++];
            }
        }
        printf("%-4d %-18s %-18s %-14s ", k, esq, dir, copiado);
        imprime_vetor(a, ini, fim);
        printf("\n");
    }
    free(aux);
    return comp;
}
