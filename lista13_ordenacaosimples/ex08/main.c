#include <stdio.h>
#include "ordenacao.h"

int main() {
    int v[] = {14, 7, 3, 11, 5, 9, 1, 8};
    int n = 8;
    Estat e;

    iniciarEstat(&e, 1);
    printf("Posições numeradas a partir de 0.\n");
    printf("Vetor inicial: ");
    imprimirVetor(v, n);
    printf("\n\n");

    shellSort(v, n, &e);

    printf("Vetor final: ");
    imprimirVetor(v, n);
    printf("\n");
    printf("Total de comparações: %ld\n", e.comparacoes);
    printf("Total de deslocamentos: %ld\n", e.deslocamentos);
    return 0;
}
