#include <stdio.h>
#include "heap.h"

int main() {
    int v[] = {50, 30, 40, 10, 25, 35, 20};
    Heap *h = criaHeapDeVetor(v, 7, MAX_HEAP);
    long antes;
    long trocas60;

    printf("Legenda: árvore girada 90 graus (filho direito acima, esquerdo abaixo).\n\n");

    printf("a) Árvore do vetor ");
    imprimirVetor(h);
    printf(":\n");
    imprimirArvore(h);
    printf("\n");

    printf("b) Inserções\n");
    definirModo(h, 1);
    inserir(h, 45);
    printf("--------------------------------------------------\n");
    antes = h->trocas;
    inserir(h, 60);
    trocas60 = h->trocas - antes;
    printf("--------------------------------------------------\n");
    definirModo(h, 0);

    printf("Árvore final:\n");
    imprimirArvore(h);
    printf("\n");

    printf("c) Trocas na inserção do 60: %ld\n", trocas60);
    printf("   Com 9 elementos a altura é ⌊log2 9⌋ = 3 e cada troca sobe o nó um nível.\n");
    printf("   O nó novo nasce no nível 3 (posição 9) e só pode subir até a raiz (nível 0), então 3 trocas é o máximo possível.\n");

    liberaHeap(h);
    return 0;
}
