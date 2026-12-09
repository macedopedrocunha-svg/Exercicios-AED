#include <stdio.h>
#include "saidas.h"

int main(void)
{
    int v[8] = {6, 3, 8, 1, 7, 2, 5, 4}, i, j, achou;
    static const char *sa[] = {
        "2 3 4 1 5 6 7 8", "1 2 4 3 5 6 7 8", "1 2 3 4 5 6 7 8", "1 2 3 4 5 6 7 8"};
    static const char *sb[] = {
        "3 6 8 1 7 2 5 4", "3 6 8 1 7 2 5 4", "1 3 6 8 7 2 5 4", "1 3 6 7 8 2 5 4",
        "1 2 3 6 7 8 5 4", "1 2 3 5 6 7 8 4", "1 2 3 4 5 6 7 8"};
    static const char *sc[] = {
        "3 6 8 1 7 2 5 4", "3 6 1 8 7 2 5 4", "1 3 6 8 7 2 5 4", "1 3 6 8 2 7 5 4",
        "1 3 6 8 2 7 4 5", "1 3 6 8 2 4 5 7", "1 2 3 4 5 6 7 8"};
    const char *const *dadas[3] = {sa, sb, sc};
    int tamanhos[3] = {4, 7, 7};
    const char *nomes_saida[3] = {"A", "B", "C"};
    const char *nomes[3] = {"Insertion Sort", "Merge Sort", "Quick Sort"};
    const char *justif[3] = {
        "7 linhas = n-1 iteracoes do laco externo; a cada linha o prefixo ordenado cresce em 1\n    elemento (primeira linha: 3 6 | 8 1 7 2 5 4) e o restante do vetor nao e tocado.",
        "7 linhas = n-1 intercalacoes; as linhas mostram pares (3 6), (1 8), o bloco 1 3 6 8, os pares\n    (2 7), (4 5) e o bloco 2 4 5 7, isto e, intercalacao de baixo para cima nas metades.",
        "4 linhas = Partition de trechos com 2 ou mais elementos; a primeira linha mostra o pivo 6\n    na posicao 5, com menores a esquerda e maiores a direita."};
    const char *melhor[3] = {"O(n)", "O(n log n)", "O(n log n)"};
    const char *pior[3] = {"O(n^2)", "O(n log n)", "O(n^2)"};
    Saida gerada[3];

    saida_insertion(v, 8, &gerada[0]);
    saida_merge(v, 8, &gerada[1]);
    saida_quick(v, 8, &gerada[2]);

    printf("EXERCICIO 9 - v = [6 3 8 1 7 2 5 4]\n\n");
    for (i = 0; i < 3; i++) {
        achou = -1;
        for (j = 0; j < 3; j++)
            if (saida_confere(&gerada[j], dadas[i], tamanhos[i]))
                achou = j;
        printf("Saida %s: %s\n", nomes_saida[i], achou >= 0 ? nomes[achou] : "nao identificada");
        if (achou >= 0) {
            printf("    %s\n", justif[achou]);
            printf("    Melhor caso: %s | Pior caso: %s\n\n", melhor[achou], pior[achou]);
        }
    }

    printf("Custos:\n");
    printf("  %-16s %-14s %-14s\n", "Algoritmo", "Melhor caso", "Pior caso");
    for (i = 0; i < 3; i++)
        printf("  %-16s %-14s %-14s\n", nomes[i], melhor[i], pior[i]);
    printf("\n  Insertion: melhor com vetor ja ordenado, pior com vetor invertido.\n");
    printf("  Merge: sempre divide ao meio, O(n log n) em qualquer entrada.\n");
    printf("  Quick: melhor com pivos que dividem ao meio, pior com pivo sempre no extremo (vetor ordenado).\n");
    return 0;
}
