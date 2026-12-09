#include <stdio.h>
#include "lista.h"

int main(void)
{
    int dados[8] = {6, 3, 8, 1, 7, 2, 5, 4}, i;
    No *l = NULL;

    printf("EXERCICIO 4\n\n");
    printf("a) Quick Sort: em memoria, com acesso aleatorio, e o mais rapido na pratica (constante\n");
    printf("   baixa, boa localidade de cache, ordena no lugar).\n");
    printf("b) Merge Sort: e estavel, entao os empates mantem a ordem alfabetica anterior.\n");
    printf("c) Merge Sort: nao precisa de acesso aleatorio e intercala religando ponteiros, sem\n");
    printf("   memoria extra para os dados.\n");
    printf("d) Merge Sort: garante O(n log n) em qualquer entrada, enquanto o Quick Sort pode\n");
    printf("   chegar a O(n^2) com entradas escolhidas por terceiros.\n");
    printf("e) Quick Sort: ordena no lugar, usando apenas O(log n) de pilha; o Merge Sort exige O(n).\n\n");

    printf("Demonstracao de Merge Sort em lista encadeada:\n");
    for (i = 0; i < 8; i++)
        l = lista_inserir_fim(l, dados[i]);
    printf("  antes : ");
    lista_imprimir(l);
    l = lista_merge_sort(l);
    printf("  depois: ");
    lista_imprimir(l);
    lista_liberar(l);
    return 0;
}
