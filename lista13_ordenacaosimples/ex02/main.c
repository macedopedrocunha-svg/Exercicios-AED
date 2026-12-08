#include <stdio.h>
#include <string.h>
#include "ordenacao.h"

#define MAXV 1024

typedef void (*Ordenador)(int *, int, Estat *);

long medir(Ordenador f, int *entrada, int n) {
    int v[MAXV];
    Estat e;
    memcpy(v, entrada, sizeof(int) * n);
    iniciarEstat(&e, 0);
    f(v, n, &e);
    return e.comparacoes;
}

void ordenado(int *v, int n) {
    int i;
    for (i = 0; i < n; i++) {
        v[i] = i;
    }
}

void inverso(int *v, int n) {
    int i;
    for (i = 0; i < n; i++) {
        v[i] = n - i;
    }
}

void piorShell(int *v, int n) {
    int k;
    for (k = 0; k < n / 2; k++) {
        v[2 * k] = n / 2 + k;
        v[2 * k + 1] = k;
    }
}

int main() {
    const char *nomes[] = {"Bubble (com flag)", "Selection", "Insertion", "Shell (n/2)"};
    Ordenador metodos[] = {bubbleSortFlag, selectionSort, insertionSort, shellSort};
    int tamanhos[] = {16, 128, 1024};
    int a[MAXV];
    int b[MAXV];
    int m;
    int t;
    int n;

    printf("Tabela de complexidade de tempo\n\n");
    printf("  %-18s %-14s %-10s %s\n", "Método", "Melhor caso", "Pior caso", "Entrada do melhor caso");
    printf("  %-18s %-14s %-10s %s\n", "Bubble (com flag)", "O(n)", "O(n^2)", "vetor já ordenado (uma passada sem trocas)");
    printf("  %-18s %-14s %-10s %s\n", "Selection", "O(n^2)", "O(n^2)", "qualquer entrada (o custo não depende da ordem dos dados)");
    printf("  %-18s %-14s %-10s %s\n", "Insertion", "O(n)", "O(n^2)", "vetor já ordenado");
    printf("  %-18s %-14s %-10s %s\n\n", "Shell (n/2)", "O(n log n)", "O(n^2)", "vetor já ordenado");

    printf("a) Por que o Selection Sort não tem melhor caso O(n), mesmo com o vetor já ordenado?\n");
    printf("   Para cada posição i ele precisa varrer todo o restante do vetor para ter certeza de qual é o menor, e essa varredura não depende da ordem dos dados.\n");
    printf("   O número de comparações é sempre (n-1) + (n-2) + ... + 1 = n(n-1)/2, ordenado ou não.\n\n");

    printf("b) Pior caso do Bubble e do Insertion: vetor em ordem inversa.\n");
    printf("   Nele os dois fazem n(n-1)/2 comparações (Bubble: passadas de n-1, n-2, ..., 1 comparações; Insertion: 1, 2, ..., n-1 comparações).\n\n");

    printf("Medição de comparações (melhor caso = vetor ordenado; pior caso = vetor inverso; Shell: entrada de pior caso conhecida):\n\n");
    printf("  %-18s %6s %14s %14s\n", "Método", "n", "melhor caso", "pior caso");
    for (m = 0; m < 4; m++) {
        for (t = 0; t < 3; t++) {
            n = tamanhos[t];
            ordenado(a, n);
            if (m == 3) {
                piorShell(b, n);
            } else {
                inverso(b, n);
            }
            printf("  %-18s %6d %14ld %14ld\n", nomes[m], n, medir(metodos[m], a, n), medir(metodos[m], b, n));
        }
    }
    printf("\n");
    printf("Referências: n-1 e n(n-1)/2 para n = 16, 128, 1024: ");
    for (t = 0; t < 3; t++) {
        n = tamanhos[t];
        printf("(%d, %d) ", n - 1, n * (n - 1) / 2);
    }
    printf("\n");
    return 0;
}
