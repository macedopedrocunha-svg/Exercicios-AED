#include <stdio.h>
#include "ordenacao.h"

int main() {
    int v[] = {2, 5, 1, 3, 6, 7};
    int n = 6;
    int p;
    int primeira = -1;
    long depois = 0;
    Estat e;

    iniciarEstat(&e, 1);
    printf("Vetor inicial: ");
    imprimirVetor(v, n);
    printf("\n\n");

    bubbleSort(v, n, &e);

    for (p = 0; p < e.qtdSnap; p++) {
        if (primeira == -1 && estaOrdenado(e.snap[p], n)) {
            primeira = p;
        }
    }
    for (p = primeira + 1; p < e.qtdSnap; p++) {
        depois += e.compPasso[p];
    }

    printf("\nTotal de comparações: %ld\n", e.comparacoes);
    printf("Total de trocas: %ld\n", e.trocas);
    printf("O vetor já estava ordenado ao final da passada %d\n", primeira + 1);
    printf("Comparações feitas depois disso: %ld\n", depois);
    return 0;
}
