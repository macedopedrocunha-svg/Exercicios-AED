#include <stdio.h>
#include "particao.h"

void imprime_vetor(const int *a, int n)
{
    int i;
    printf("[");
    for (i = 0; i < n; i++)
        printf("%d%s", a[i], i < n - 1 ? ", " : "");
    printf("]");
}

int particiona_trace(int *a, int ini, int fim, int *comparacoes)
{
    int pivo = a[ini], esq = ini + 1, dir = fim, t, n = fim + 1;

    *comparacoes = 0;
    printf("pivo = A[%d] = %d\n", ini, pivo);
    while (esq <= dir) {
        while (esq <= dir) {
            (*comparacoes)++;
            if (a[esq] <= pivo) {
                printf("esq=%d: A[%d]=%d <= %d -> esq avanca\n", esq, esq, a[esq], pivo);
                esq++;
            } else {
                printf("esq=%d: A[%d]=%d > %d -> esq para\n", esq, esq, a[esq], pivo);
                break;
            }
        }
        while (esq <= dir) {
            (*comparacoes)++;
            if (a[dir] > pivo) {
                printf("dir=%d: A[%d]=%d > %d -> dir avanca\n", dir, dir, a[dir], pivo);
                dir--;
            } else {
                printf("dir=%d: A[%d]=%d <= %d -> dir para\n", dir, dir, a[dir], pivo);
                break;
            }
        }
        if (esq < dir) {
            printf("troca A[%d]=%d com A[%d]=%d -> ", esq, a[esq], dir, a[dir]);
            t = a[esq];
            a[esq] = a[dir];
            a[dir] = t;
            imprime_vetor(a, n);
            printf("\n");
            esq++;
            dir--;
        }
    }
    printf("indices se cruzaram: esq=%d, dir=%d\n", esq, dir);
    printf("troca do pivo A[%d]=%d com A[%d]=%d -> ", ini, a[ini], dir, a[dir]);
    t = a[ini];
    a[ini] = a[dir];
    a[dir] = t;
    imprime_vetor(a, n);
    printf("\n");
    return dir;
}
