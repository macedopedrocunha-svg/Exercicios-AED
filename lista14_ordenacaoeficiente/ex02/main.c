#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ordenacao.h"

static int log2i(int n)
{
    int k = 0;
    while (n > 1) {
        n >>= 1;
        k++;
    }
    return k;
}

static void gera(int *v, int n, int tipo)
{
    int i;
    for (i = 0; i < n; i++) {
        if (tipo == 0)
            v[i] = i;
        else if (tipo == 1)
            v[i] = n - i;
        else
            v[i] = rand() % 100000;
    }
}

int main(void)
{
    int i, n, nivel, tipo, *v, *w;
    const char *nomes[3] = {"ordenada", "inversa", "aleatoria"};
    EstatMerge e;
    long total, c1, c2;

    printf("EXERCICIO 2\n\n");
    printf("%-12s %-12s %-12s %-12s %-14s %-8s\n", "Metodo", "Melhor caso", "Caso medio", "Pior caso", "Memoria extra", "Estavel");
    printf("%-12s %-12s %-12s %-12s %-14s %-8s\n", "Merge Sort", "O(n log n)", "O(n log n)", "O(n log n)", "O(n)", "Sim");
    printf("%-12s %-12s %-12s %-12s %-14s %-8s\n\n", "Quick Sort", "O(n log n)", "O(n log n)", "O(n^2)", "O(log n)", "Nao");

    printf("a) Merge Sort: niveis da arvore de recursao (n = 16)\n");
    n = 16;
    v = malloc(n * sizeof(int));
    srand(7);
    gera(v, n, 2);
    e = merge_sort_niveis(v, n);
    printf("  %-8s %-14s %-18s %-22s\n", "Nivel", "Intercalacoes", "Tamanho do trecho", "Elementos intercalados");
    total = 0;
    for (nivel = 0; nivel < e.niveis; nivel++) {
        printf("  %-8d %-14ld %-18d %-22ld\n", nivel, e.intercalacoes[nivel], n >> nivel, e.elementos[nivel]);
        total += e.elementos[nivel];
    }
    printf("  Niveis com trabalho = log2(n) = %d; trabalho por nivel = n = %d; total = n log n = %ld\n", e.niveis, n, total);
    printf("  O vetor e sempre dividido ao meio, entao a altura e log2(n) para qualquer entrada,\n");
    printf("  e cada nivel intercala todos os n elementos uma vez: O(n) por nivel x log n niveis.\n\n");
    free(v);

    n = 1024;
    v = malloc(n * sizeof(int));
    printf("  Comparacoes (n = %d, limite n log2 n = %d):\n", n, n * log2i(n));
    for (tipo = 0; tipo < 3; tipo++) {
        gera(v, n, tipo);
        e = merge_sort_niveis(v, n);
        total = 0;
        for (nivel = 0; nivel < e.niveis; nivel++)
            total += e.elementos[nivel];
        printf("    entrada %-10s comparacoes = %-6ld elementos intercalados = %ld\n", nomes[tipo], e.comparacoes, total);
    }
    free(v);

    printf("\nb) Quick Sort com primeiro elemento como pivo\n");
    printf("  Pior caso: o pivo e sempre o menor (ou o maior) elemento do trecho, como em um vetor\n");
    printf("  ja ordenado. Partition gera trechos de tamanho 0 e n-1, a recursao tem n niveis e o\n");
    printf("  custo total e (n-1) + (n-2) + ... + 1 = O(n^2).\n");
    printf("  Exemplo: [1, 2, 3, 4, 5, 6, 7, 8].\n");
    printf("  Melhoria: mediana de tres (primeiro, meio e ultimo) ou pivo aleatorio.\n\n");

    printf("  %-8s %-10s %-18s %-18s\n", "n", "entrada", "pivo primeiro", "mediana de tres");
    for (i = 0; i < 4; i++) {
        n = (i == 0) ? 8 : (i == 1) ? 100 : (i == 2) ? 1000 : 2000;
        v = malloc(n * sizeof(int));
        w = malloc(n * sizeof(int));
        gera(v, n, 0);
        memcpy(w, v, n * sizeof(int));
        c1 = quick_sort_comparacoes(v, n, PIVO_PRIMEIRO);
        c2 = quick_sort_comparacoes(w, n, PIVO_MEDIANA3);
        printf("  %-8d %-10s %-18ld %-18ld\n", n, "ordenada", c1, c2);
        free(v);
        free(w);
    }
    return 0;
}
