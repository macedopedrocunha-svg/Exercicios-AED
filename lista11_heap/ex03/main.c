#include <stdio.h>
#include <stdlib.h>
#include "heap.h"

int pisoLog2(int n) {
    int lg = 0;
    while ((1 << (lg + 1)) <= n) {
        lg++;
    }
    return lg;
}

int alturaDoUltimo(int n) {
    int d = 0;
    int i = n;
    while (i > 1) {
        i = i / 2;
        d++;
    }
    return d;
}

void indices(int pos, int n) {
    int p = pos / 2;
    int e = 2 * pos;
    int d = 2 * pos + 1;
    printf("   posição %d: pai = ", pos);
    if (p >= 1) {
        printf("%d", p);
    } else {
        printf("nenhum (raiz)");
    }
    printf(", filho esquerdo = ");
    if (e <= n) {
        printf("%d", e);
    } else {
        printf("nenhum");
    }
    printf(", filho direito = ");
    if (d <= n) {
        printf("%d", d);
    } else {
        printf("nenhum");
    }
    printf("   (em índices a partir de 0: pai = %d, filhos = %d e %d)\n", indicePai(pos - 1), indiceEsq(pos - 1), indiceDir(pos - 1));
}

int main() {
    int n = 12;
    int i;
    int ok = 1;
    int t;
    int k;
    int maxIns = 0;
    int maxRem = 0;
    int valor;

    printf("Posições numeradas a partir de 1: pai(i) = i/2, esquerdo(i) = 2i, direito(i) = 2i+1.\n\n");

    printf("a) Índices do pai e dos filhos (n = %d)\n", n);
    indices(4, n);
    indices(5, n);
    printf("\n");

    printf("b) Folhas: posições %d a %d (a partir de n/2 + 1)\n\n", n / 2 + 1, n);

    printf("c) Altura da árvore: %d (piso de log2 %d)\n", pisoLog2(n), n);
    printf("   Pior caso de uma inserção: %d trocas (o nó novo sobe da folha até a raiz)\n", pisoLog2(n));
    printf("   Pior caso de uma remoção: %d trocas (o elemento que vai para a raiz desce até uma folha)\n", pisoLog2(n));

    srand(12);
    for (t = 0; t < 100000; t++) {
        Heap *h = criaHeap(32, MAX_HEAP);
        long antes;
        for (k = 0; k < n - 1; k++) {
            inserir(h, rand() % 1000);
        }
        antes = h->trocas;
        inserir(h, rand() % 1000);
        if (h->trocas - antes > maxIns) {
            maxIns = (int)(h->trocas - antes);
        }
        antes = h->trocas;
        removerRaiz(h, &valor);
        if (h->trocas - antes > maxRem) {
            maxRem = (int)(h->trocas - antes);
        }
        liberaHeap(h);
    }
    printf("   Verificação com 100000 heaps aleatórios de 12 elementos: máximo de trocas observado na inserção = %d, na remoção = %d\n\n", maxIns, maxRem);

    for (i = 1; i <= 100000; i++) {
        if (alturaDoUltimo(i) != pisoLog2(i)) {
            ok = 0;
        }
    }
    printf("d) Por que a altura é ⌊log2 n⌋:\n");
    printf("   O heap é uma árvore completa: todos os níveis, exceto possivelmente o último, estão cheios, e o último é preenchido da esquerda para a direita.\n");
    printf("   Os níveis 0 a h-1 cheios têm 2^h - 1 nós e o nível h tem de 1 a 2^h nós, então 2^h <= n < 2^(h+1), ou seja, h = ⌊log2 n⌋.\n");
    printf("   Inserir e remover percorrem um único caminho entre a raiz e uma folha, fazendo um número constante de operações por nível; logo custam O(h) = O(log n).\n");
    printf("   Conferência da fórmula para n = 1 a 100000: %s\n", ok ? "confere" : "falhou");
    return 0;
}
