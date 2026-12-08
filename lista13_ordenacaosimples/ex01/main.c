#include <stdio.h>
#include <stdlib.h>
#include "estabilidade.h"

typedef void (*Ordenador)(Registro *, int);

void bubbleAdaptado(Registro *v, int n) {
    bubbleRegistros(v, n);
}

void selectionAdaptado(Registro *v, int n) {
    selectionRegistros(v, n, 0);
}

void insertionAdaptado(Registro *v, int n) {
    insertionRegistros(v, n);
}

void shellAdaptado(Registro *v, int n) {
    shellRegistros(v, n);
}

int main() {
    const char *nomes[] = {"Bubble Sort", "Selection Sort", "Insertion Sort", "Shell Sort"};
    Ordenador metodos[] = {bubbleAdaptado, selectionAdaptado, insertionAdaptado, shellAdaptado};
    int violacoes[4] = {0, 0, 0, 0};
    int trials = 20000;
    int n = 8;
    int m;
    int t;
    int i;
    Registro v[8];
    Registro demo[3] = {{2, 'a', 0}, {2, 'b', 1}, {1, 'c', 2}};

    printf("Ordenação estável: registros com chaves iguais permanecem na mesma ordem relativa que tinham antes da ordenação.\n");
    printf("Ordenação in-place: ordena no próprio vetor, usando apenas uma quantidade constante O(1) de memória auxiliar.\n\n");

    srand(2026);
    for (t = 0; t < trials; t++) {
        for (m = 0; m < 4; m++) {
            for (i = 0; i < n; i++) {
                v[i].chave = rand() % 4;
                v[i].rotulo = (char)('a' + i);
                v[i].ordem = i;
            }
            metodos[m](v, n);
            if (!ehEstavel(v, n)) {
                violacoes[m]++;
            }
        }
    }

    printf("Classificação (estabilidade medida em %d vetores aleatórios de %d registros com chaves repetidas):\n", trials, n);
    printf("  %-16s %-10s %-10s %s\n", "Método", "In-place", "Estável", "Medição");
    for (m = 0; m < 4; m++) {
        printf("  %-16s %-10s %-10s %d violações de ordem entre chaves iguais\n",
               nomes[m], "sim", violacoes[m] == 0 ? "sim" : "não", violacoes[m]);
    }
    printf("\n");
    printf("Todos os quatro usam apenas variáveis auxiliares (aux, x, min, h, i, j), sem vetor extra: são in-place.\n");
    printf("Bubble e Insertion só movem um elemento além de outro quando ele é estritamente maior, então não invertem chaves iguais.\n");
    printf("Selection e Shell trocam elementos distantes e podem passar um elemento por cima de outro de mesma chave.\n\n");

    printf("Selection Sort perdendo a estabilidade, com três elementos (2a e 2b têm a mesma chave):\n");
    printf("  vetor inicial: ");
    imprimirRegistros(demo, 3);
    printf("\n");
    selectionRegistros(demo, 3, 1);
    printf("  vetor final: ");
    imprimirRegistros(demo, 3);
    printf("\n");
    printf("  Antes, 2a vinha antes de 2b; depois, 2b vem antes de 2a. A troca de 2a com o 1 levou 2a para depois de 2b.\n");

    return 0;
}
