#include <stdio.h>
#include <string.h>
#include "item.h"

int main(void)
{
    Item base[5] = {{3, 'a'}, {1, 'b'}, {3, 'c'}, {1, 'd'}, {3, 'e'}};
    Item v[5], par[2] = {{5, 'A'}, {5, 'B'}};

    printf("EXERCICIO 3\n\n");
    printf("a) Merge Sort com aux[j] < aux[i]\n");
    printf("  Em empate, aux[j] nao e menor que aux[i]; entao desce o elemento da ESQUERDA.\n");
    printf("  A metade esquerda vem antes da direita no vetor original, logo a ordem relativa\n");
    printf("  dos iguais e preservada: o Merge Sort e estavel.\n");
    printf("  Com <=, em empate desceria o da DIREITA primeiro, invertendo a ordem dos iguais:\n");
    printf("  o Merge Sort deixaria de ser estavel (e faria uma comparacao a mais sem ganho).\n\n");

    printf("  Entrada                 : ");
    imprime_itens(base, 5);
    memcpy(v, base, sizeof(base));
    merge_sort_itens(v, 5, 1);
    printf("  Merge com <  (estavel)  : ");
    imprime_itens(v, 5);
    memcpy(v, base, sizeof(base));
    merge_sort_itens(v, 5, 0);
    printf("  Merge com <= (instavel) : ");
    imprime_itens(v, 5);

    printf("\nb) Quick Sort com dois elementos iguais\n");
    printf("  Entrada: (5,A) (5,B)\n");
    printf("  Pivo = (5,A) em A[0]; esq = 1: A[1]=5 <= 5, esq avanca para 2 e passa de dir = 1.\n");
    printf("  Os indices se cruzam sem troca interna; Partition troca o pivo A[0] com A[dir=1].\n");
    printf("  Resultado: (5,B) (5,A); a ordem original dos iguais foi invertida.\n\n");
    printf("  Entrada  : ");
    imprime_itens(par, 2);
    quick_sort_itens(par, 2);
    printf("  Saida    : ");
    imprime_itens(par, 2);
    return 0;
}
