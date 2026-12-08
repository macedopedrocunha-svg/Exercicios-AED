#include <stdio.h>
#include <stdlib.h>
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

int main() {
    const char *nomes[] = {"sem melhorias", "limite n-1-i", "limite n-1-i + flag"};
    Ordenador metodos[] = {bubbleSortIngenuo, bubbleSort, bubbleSortFlag};
    int n = 1000;
    int ord[MAXV];
    int inv[MAXV];
    int alea[MAXV];
    int quase[MAXV];
    int i;
    int m;

    srand(3);
    for (i = 0; i < n; i++) {
        ord[i] = i;
        inv[i] = n - i;
        alea[i] = rand() % 100000;
        quase[i] = i;
    }
    quase[n - 2] = quase[n - 1];
    quase[n - 1] = n - 2;

    printf("Melhoria 1: parar a passada interna em n-1-i\n");
    printf("   Ao final da passada i, os i+1 maiores elementos já estão nas posições finais, no fim do vetor.\n");
    printf("   Comparar esses elementos de novo é trabalho inútil. O limite n-1-i elimina essas comparações e reduz o total de (n-1)^2 para n(n-1)/2.\n\n");

    printf("Melhoria 2: encerrar quando uma passada não faz trocas (flag)\n");
    printf("   Uma passada sem nenhuma troca prova que todos os pares adjacentes estão em ordem, ou seja, o vetor já está ordenado.\n");
    printf("   Então as passadas restantes são dispensadas: em um vetor ordenado são só n-1 comparações, em vez de n(n-1)/2.\n\n");

    printf("Por que o pior caso continua O(n^2):\n");
    printf("   Em um vetor em ordem inversa cada passada ainda faz pelo menos uma troca, então a flag nunca interrompe o laço.\n");
    printf("   O limite n-1-i só poupa metade das comparações (n(n-1)/2 em vez de (n-1)^2), o que é uma constante: n(n-1)/2 continua sendo O(n^2).\n\n");

    printf("Medição de comparações (n = %d):\n", n);
    printf("  %-22s %12s %12s %12s %12s\n", "Versão", "ordenado", "inverso", "aleatório", "quase ord.");
    for (m = 0; m < 3; m++) {
        printf("  %-22s %12ld %12ld %12ld %12ld\n", nomes[m],
               medir(metodos[m], ord, n), medir(metodos[m], inv, n),
               medir(metodos[m], alea, n), medir(metodos[m], quase, n));
    }
    printf("\n");
    printf("Referências: (n-1)^2 = %d, n(n-1)/2 = %d, n-1 = %d\n", (n - 1) * (n - 1), n * (n - 1) / 2, n - 1);
    return 0;
}
