#include <stdio.h>
#include "particao.h"

int main(void)
{
    int a[7] = {6, 9, 2, 7, 1, 8, 4}, p, comp;

    printf("EXERCICIO 7 - Partition(A, 0, 6)\n\n");
    printf("A = ");
    imprime_vetor(a, 7);
    printf("\n\n");
    p = particiona_trace(a, 0, 6, &comp);
    printf("\nVetor final: ");
    imprime_vetor(a, 7);
    printf("\nComparacoes: %d\n", comp);
    printf("O pivo terminou na posicao %d\n", p);
    return 0;
}
