#include <stdio.h>
#include <stdlib.h>
#include "dc.h"

int main(void)
{
    int n = 1024, i, k, tam, *a, *b, *s;
    int ks[3] = {4, 10, 20};
    Custo m, q;

    a = malloc(n * sizeof(int));
    b = malloc(n * sizeof(int));
    srand(42);
    for (i = 0; i < n; i++)
        a[i] = b[i] = rand() % 100000;

    printf("EXERCICIO 1 - DIVISAO E CONQUISTA\n\n");
    printf("As tres etapas:\n");
    printf("  1) Dividir    : quebrar o problema em subproblemas menores do mesmo tipo.\n");
    printf("  2) Conquistar : resolver cada subproblema recursivamente (caso base: 0 ou 1 elemento).\n");
    printf("  3) Combinar   : juntar as solucoes dos subproblemas na solucao do problema original.\n\n");

    printf("Merge Sort\n");
    printf("  Dividir    : calcula o meio do trecho, custo O(1).\n");
    printf("  Conquistar : duas chamadas recursivas, uma para cada metade.\n");
    printf("  Combinar   : intercalacao das duas metades ordenadas, custo O(n). O trabalho esta aqui.\n\n");

    printf("Quick Sort\n");
    printf("  Dividir    : Partition separa menores e maiores que o pivo, custo O(n). O trabalho esta aqui.\n");
    printf("  Conquistar : duas chamadas recursivas, uma para cada lado do pivo.\n");
    printf("  Combinar   : nada a fazer, o vetor ja fica ordenado no lugar, custo O(1).\n\n");

    m = merge_sort_custo(a, n);
    q = quick_sort_custo(b, n);
    printf("Medicao com n = %d elementos aleatorios:\n", n);
    printf("  %-12s %-22s %-22s\n", "Metodo", "Trabalho em Dividir", "Trabalho em Combinar");
    printf("  %-12s %-22ld %-22ld\n", "Merge Sort", m.dividir, m.combinar);
    printf("  %-12s %-22ld %-22ld\n\n", "Quick Sort", q.dividir, q.combinar);

    printf("Busca binaria\n");
    printf("  Dividir    : calcula o meio e compara com a chave.\n");
    printf("  Conquistar : continua em UMA unica metade; a outra e descartada.\n");
    printf("  Combinar   : nada a fazer.\n");
    printf("  Recorrencia: T(n) = T(n/2) + O(1)  ->  O(log n).\n");
    printf("  Merge/Quick: T(n) = 2T(n/2) + O(n) ->  O(n log n), pois resolvem DOIS subproblemas\n");
    printf("  e fazem O(n) de trabalho em cada nivel da recursao.\n\n");

    printf("Passos da busca binaria (chave ausente):\n");
    printf("  %-12s %-8s\n", "n", "passos");
    for (i = 0; i < 3; i++) {
        k = ks[i];
        tam = 1 << k;
        s = malloc(tam * sizeof(int));
        for (n = 0; n < tam; n++)
            s[n] = 2 * n;
        printf("  %-12d %-8d\n", tam, busca_binaria_passos(s, tam, 1));
        free(s);
    }

    free(a);
    free(b);
    return 0;
}
