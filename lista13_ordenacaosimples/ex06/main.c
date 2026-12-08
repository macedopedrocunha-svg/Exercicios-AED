#include <stdio.h>
#include "ordenacao.h"

int main() {
    int v[] = {5, 2, 8, 1, 9, 3};
    int n = 6;
    int p;
    Estat e;

    iniciarEstat(&e, 1);
    printf("Vetor inicial: ");
    imprimirVetor(v, n);
    printf("\n\n");

    selectionSort(v, n, &e);

    printf("\nTotal de comparações: %ld\n", e.comparacoes);
    printf("Total de trocas (uma por iteração, inclusive com ele mesmo): %ld\n", e.trocas);
    printf("Iterações em que o elemento trocou com ele mesmo: ");
    for (p = 0; p < e.qtdSnap; p++) {
        if (e.minIdx[p] == p) {
            printf("i = %d ", p);
        }
    }
    printf("\n");
    return 0;
}
