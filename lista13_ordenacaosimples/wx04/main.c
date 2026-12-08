#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ordenacao.h"

#define MAXV 8192

typedef void (*Ordenador)(int *, int, Estat *);

void medir(const char *nome, Ordenador f, int *entrada, int n) {
    static int v[MAXV];
    static Estat e;
    memcpy(v, entrada, sizeof(int) * n);
    iniciarEstat(&e, 0);
    f(v, n, &e);
    printf("  %-16s comparações: %9ld   trocas: %7ld   deslocamentos: %9ld\n", nome, e.comparacoes, e.trocas, e.deslocamentos);
}

void todos(int *entrada, int n) {
    medir("Bubble (flag)", bubbleSortFlag, entrada, n);
    medir("Selection", selectionSort, entrada, n);
    medir("Insertion", insertionSort, entrada, n);
    medir("Shell", shellSort, entrada, n);
    printf("\n");
}

int main() {
    static int v[MAXV];
    static Estat e;
    int n;
    int i;
    int k;
    int tam = 0;
    int chegada[] = {7, 3, 9, 1, 5, 8};

    printf("a) Vetor de 50 elementos que chega quase ordenado: Insertion Sort.\n");
    printf("   Cada elemento só é deslocado até a poucas posições de onde está, então o custo fica perto de O(n).\n\n");
    n = 50;
    srand(5);
    for (i = 0; i < n; i++) {
        v[i] = i;
    }
    for (k = 0; k < 3; k++) {
        int p = rand() % (n - 1);
        int aux = v[p];
        v[p] = v[p + 1];
        v[p + 1] = aux;
    }
    todos(v, n);

    printf("b) Registros grandes, em que cada troca é muito cara: Selection Sort.\n");
    printf("   Ele faz no máximo n-1 trocas, contra O(n^2) movimentos dos outros métodos.\n\n");
    n = 1000;
    for (i = 0; i < n; i++) {
        v[i] = rand() % 100000;
    }
    todos(v, n);

    printf("c) Valores que chegam um a um e precisam ficar sempre ordenados: Insertion Sort (inserção em vetor já ordenado).\n");
    printf("   Cada novo valor é inserido na posição certa deslocando só os maiores, sem reordenar tudo; o vetor está ordenado depois de cada chegada.\n");
    iniciarEstat(&e, 0);
    for (i = 0; i < 6; i++) {
        inserirOrdenado(v, &tam, chegada[i], &e);
        printf("  chegou %d: ", chegada[i]);
        imprimirVetor(v, tam);
        printf("\n");
    }
    printf("  comparações: %ld, deslocamentos: %ld\n\n", e.comparacoes, e.deslocamentos);

    printf("d) Alguns milhares de elementos em um sistema com pouca memória e sem recursão: Shell Sort.\n");
    printf("   É in-place, iterativo e muito mais rápido que os métodos O(n^2) para milhares de elementos, sem usar pilha de recursão nem vetor auxiliar.\n\n");
    n = 5000;
    for (i = 0; i < n; i++) {
        v[i] = rand() % 100000;
    }
    todos(v, n);

    return 0;
}
