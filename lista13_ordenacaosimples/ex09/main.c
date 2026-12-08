#include <stdio.h>
#include <string.h>
#include "ordenacao.h"

typedef void (*Ordenador)(int *, int, Estat *);

typedef struct {
    const char *nome;
    int linhas;
    int v[7][8];
} Saida;

int confere(Ordenador f, Saida *s, int *original, int n) {
    int v[8];
    int i;
    int k;
    Estat e;
    memcpy(v, original, sizeof(int) * n);
    iniciarEstat(&e, 0);
    f(v, n, &e);
    if (e.qtdSnap != s->linhas) {
        return 0;
    }
    for (i = 0; i < s->linhas; i++) {
        for (k = 0; k < n; k++) {
            if (e.snap[i][k] != s->v[i][k]) {
                return 0;
            }
        }
    }
    return 1;
}

long comparacoesOrdenado(Ordenador f, int n) {
    int v[1024];
    int i;
    Estat e;
    for (i = 0; i < n; i++) {
        v[i] = i;
    }
    iniciarEstat(&e, 0);
    f(v, n, &e);
    return e.comparacoes;
}

int main() {
    int original[] = {4, 7, 1, 6, 3, 8, 2, 5};
    int n = 8;
    int s;
    int m;
    const char *nomes[] = {"Bubble Sort", "Selection Sort", "Insertion Sort", "Shell Sort"};
    const char *melhores[] = {
        "O(n^2) como impresso (7 passadas completas, sem flag); com flag seria O(n)",
        "O(n^2) (sempre n(n-1)/2 comparações)",
        "O(n) (vetor já ordenado: n-1 comparações)",
        "O(n log n) (vetor já ordenado: cerca de n por valor de h, com log n valores de h)"
    };
    Ordenador metodos[] = {bubbleSort, selectionSort, insertionSort, shellSort};
    Saida saidas[4] = {
        {"Saída A", 3, {{3, 7, 1, 5, 4, 8, 2, 6}, {1, 5, 2, 6, 3, 7, 4, 8}, {1, 2, 3, 4, 5, 6, 7, 8}}},
        {"Saída B", 7, {{4, 7, 1, 6, 3, 8, 2, 5}, {1, 4, 7, 6, 3, 8, 2, 5}, {1, 4, 6, 7, 3, 8, 2, 5}, {1, 3, 4, 6, 7, 8, 2, 5}, {1, 3, 4, 6, 7, 8, 2, 5}, {1, 2, 3, 4, 6, 7, 8, 5}, {1, 2, 3, 4, 5, 6, 7, 8}}},
        {"Saída C", 7, {{4, 1, 6, 3, 7, 2, 5, 8}, {1, 4, 3, 6, 2, 5, 7, 8}, {1, 3, 4, 2, 5, 6, 7, 8}, {1, 3, 2, 4, 5, 6, 7, 8}, {1, 2, 3, 4, 5, 6, 7, 8}, {1, 2, 3, 4, 5, 6, 7, 8}, {1, 2, 3, 4, 5, 6, 7, 8}}},
        {"Saída D", 7, {{1, 7, 4, 6, 3, 8, 2, 5}, {1, 2, 4, 6, 3, 8, 7, 5}, {1, 2, 3, 6, 4, 8, 7, 5}, {1, 2, 3, 4, 6, 8, 7, 5}, {1, 2, 3, 4, 5, 8, 7, 6}, {1, 2, 3, 4, 5, 6, 7, 8}, {1, 2, 3, 4, 5, 6, 7, 8}}}
    };

    printf("Vetor original: ");
    imprimirVetor(original, n);
    printf("\n\n");

    for (s = 0; s < 4; s++) {
        int achou = -1;
        printf("%s\n", saidas[s].nome);
        for (m = 0; m < 4; m++) {
            if (confere(metodos[m], &saidas[s], original, n)) {
                achou = m;
            }
        }
        if (achou >= 0) {
            printf("  Algoritmo: %s\n", nomes[achou]);
            printf("  Melhor caso: %s\n", melhores[achou]);
            printf("  Comparações em vetor ordenado: n = 8: %ld, n = 1024: %ld\n\n",
                   comparacoesOrdenado(metodos[achou], 8), comparacoesOrdenado(metodos[achou], 1024));
        } else {
            printf("  Nenhum dos quatro algoritmos gera esta saída\n\n");
        }
    }

    printf("Por que cada identificação:\n");
    printf("  A: três linhas com h = 4, 2, 1 (n/2, n/4, n/8): Shell Sort.\n");
    printf("  B: a cada linha o prefixo ordenado cresce em um elemento: Insertion Sort.\n");
    printf("  C: a cada linha o maior elemento restante vai para o fim, e as passadas continuam mesmo com o vetor ordenado: Bubble Sort sem flag.\n");
    printf("  D: a cada linha o menor elemento restante vai para a posição i por uma troca à distância: Selection Sort.\n");
    return 0;
}
