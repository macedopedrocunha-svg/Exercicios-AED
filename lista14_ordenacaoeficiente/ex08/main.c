#include <stdio.h>
#include <string.h>
#include "quicksort_trace.h"

static int altura_minima(int n)
{
    int h = 0;
    while ((1 << h) - 1 < n)
        h++;
    return h;
}

int main(void)
{
    int a[7] = {6, 9, 2, 7, 1, 8, 4}, v[5] = {1, 2, 3, 4, 5}, w[5];
    int total, altura, cq, cm, i;

    printf("EXERCICIO 8\n\n");
    printf("a) e b) Quick Sort sobre A = [6 9 2 7 1 8 4] (a raiz e a Partition do exercicio 7)\n");
    printf("   Arvore de chamadas em pre-ordem; o recuo indica o nivel:\n\n");
    total = quick_sort_trace(a, 7, &altura);
    printf("\n   Vetor final: ");
    for (i = 0; i < 7; i++)
        printf("%d ", a[i]);
    printf("\n   Total de comparacoes: %d\n", total);
    printf("   Altura da arvore: %d (minima possivel para 7 elementos: %d)\n", altura, altura_minima(7));
    if (altura == altura_minima(7))
        printf("   A arvore ficou equilibrada.\n\n");
    else
        printf("   A arvore nao ficou perfeitamente equilibrada: o primeiro Partition dividiu 3 e 3,\n   mas o trecho [1 4 2] gerou pivo no extremo e uma chamada com 0 e outra com 2 elementos.\n\n");

    printf("c) v = [1 2 3 4 5]\n\n");
    memcpy(w, v, sizeof(v));
    cq = quick_sort_trace(w, 5, &altura);
    printf("\n   Altura da arvore do Quick Sort: %d\n", altura);
    memcpy(w, v, sizeof(v));
    cq = quick_sort_contagem(w, 5);
    memcpy(w, v, sizeof(v));
    cm = merge_sort_contagem(w, 5);
    printf("   Comparacoes Quick Sort: %d\n", cq);
    printf("   Comparacoes Merge Sort: %d\n", cm);
    printf("   Com o vetor ja ordenado, o pivo (primeiro elemento) e sempre o menor do trecho:\n");
    printf("   Partition produz trechos de 0 e n-1 elementos, a arvore vira uma lista com n niveis\n");
    printf("   e o custo e quadratico. O Merge Sort sempre divide ao meio, entao a altura e log n\n");
    printf("   e o custo independe da ordem inicial.\n");
    return 0;
}
