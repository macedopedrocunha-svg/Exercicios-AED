#include <stdio.h>
#include "mergesort_trace.h"

int main(void)
{
    int v[6] = {5, 2, 7, 1, 6, 3}, i, total;

    printf("EXERCICIO 6 - Merge Sort sobre v = [5, 2, 7, 1, 6, 3]\n\n");
    printf("Arvore de divisoes e intercalacoes (numeracao na ordem da recursao;\n");
    printf("o recuo indica o nivel da arvore):\n\n");
    total = merge_sort_trace(v, 6);
    printf("\nVetor final: ");
    for (i = 0; i < 6; i++)
        printf("%d ", v[i]);
    printf("\nTotal de comparacoes: %d\n", total);
    return 0;
}
