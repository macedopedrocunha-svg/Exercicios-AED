#include <stdio.h>
#include "heap.h"

int main() {
    int v[] = {90, 70, 70, 30, 60, 50, 20, 10, 25};
    Heap *h = criaHeapDeVetor(v, 9, MAX_HEAP);
    int valor;
    int i;

    printf("Vetor inicial: ");
    imprimirVetor(h);
    printf("\n\n");

    printf("a) Três remoções do maior elemento\n");
    definirModo(h, 1);
    for (i = 0; i < 3; i++) {
        removerRaiz(h, &valor);
        printf("Valor devolvido: %d\n", valor);
        printf("--------------------------------------------------\n");
    }
    definirModo(h, 0);
    printf("Trocas no total: %ld\n\n", h->trocas);

    printf("b) Empate entre os filhos da raiz (70 e 70) na primeira remoção\n");
    printf("   O código troca com o filho esquerdo (posição 2). A linha que decide é:\n");
    printf("       if (dir < h->n && melhor(h, h->v[dir], h->v[maior])) maior = dir;\n");
    printf("   Antes dela, o filho esquerdo já foi escolhido como maior (maior = esq). A função melhor usa comparação estrita (a > b),\n");
    printf("   então no empate 70 > 70 é falso, maior continua sendo esq e o filho direito não é escolhido.\n");

    liberaHeap(h);
    return 0;
}
