#include <stdio.h>
#include "heap.h"

int main() {
    Heap *h = criaHeap(16, MAX_HEAP);
    int chaves[] = {10, 4, 15, 20, 0, 30, 2};
    int i;

    definirModo(h, 1);
    for (i = 0; i < 7; i++) {
        inserir(h, chaves[i]);
        printf("--------------------------------------------------\n");
    }

    printf("Vetor final: ");
    imprimirVetor(h);
    printf("\n");
    printf("Total de trocas: %ld\n", h->trocas);
    printf("Total de comparações com o pai: %ld\n", h->comparacoes);

    liberaHeap(h);
    return 0;
}
