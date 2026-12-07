#include <stdio.h>
#include "heap.h"

int main() {
    Heap *h = criaHeap(16, MIN_HEAP);
    int chaves[] = {8, 3, 10, 1, 6, 14, 4, 7};
    int i;
    int valor;

    for (i = 0; i < 8; i++) {
        inserir(h, chaves[i]);
        printf("inserir %d: ", chaves[i]);
        imprimirVetor(h);
        printf("\n");
    }
    printf("\n");

    for (i = 0; i < 2; i++) {
        removerRaiz(h, &valor);
        printf("remover o menor (%d): ", valor);
        imprimirVetor(h);
        printf("\n");
    }
    printf("\n");

    printf("Árvore final (girada 90 graus, filho direito acima):\n");
    imprimirArvore(h);

    liberaHeap(h);
    return 0;
}
