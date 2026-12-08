#include <stdio.h>
#include "ordenacao.h"

int main() {
    int v[] = {6, 3, 8, 2, 7};
    int n = 5;
    Estat e;

    iniciarEstat(&e, 1);
    printf("Vetor inicial: ");
    imprimirVetor(v, n);
    printf("\n\n");

    insertionSort(v, n, &e);

    printf("\nTotal de comparações: %ld\n", e.comparacoes);
    printf("Total de deslocamentos: %ld\n", e.deslocamentos);
    return 0;
}
