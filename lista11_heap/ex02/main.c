#include <stdio.h>
#include "heap.h"

void item(char letra, int *v, int n) {
    int p;
    int f;
    int ehMax = verificarVetor(v, n, MAX_HEAP, &p, &f);
    int pMax = p;
    int fMax = f;
    int ehMin = verificarVetor(v, n, MIN_HEAP, &p, &f);

    printf("%c) ", letra);
    imprimirVetorBruto(v, n);
    printf("\n");
    if (ehMax && ehMin) {
        printf("   max-heap e min-heap (todos os elementos são iguais)\n\n");
        return;
    }
    if (ehMax) {
        printf("   max-heap\n");
        printf("   (não é min-heap: pai %d (posição %d) e filho %d (posição %d))\n\n", v[p], p + 1, v[f], f + 1);
        return;
    }
    if (ehMin) {
        printf("   min-heap\n");
        printf("   (não é max-heap: pai %d (posição %d) e filho %d (posição %d))\n\n", v[pMax], pMax + 1, v[fMax], fMax + 1);
        return;
    }
    printf("   nenhum dos dois\n");
    printf("   viola max-heap: pai %d (posição %d) e filho %d (posição %d)\n", v[pMax], pMax + 1, v[fMax], fMax + 1);
    printf("   viola min-heap: pai %d (posição %d) e filho %d (posição %d)\n\n", v[p], p + 1, v[f], f + 1);
}

int main() {
    int a[] = {95, 60, 80, 40, 55, 70, 10};
    int b[] = {95, 60, 80, 65, 55, 70, 10};
    int c[] = {1, 3, 2, 7, 4, 5, 6};
    int d[] = {50, 50, 40, 30, 50, 20, 40, 10};

    item('a', a, 7);
    item('b', b, 7);
    item('c', c, 7);
    item('d', d, 8);
    return 0;
}
