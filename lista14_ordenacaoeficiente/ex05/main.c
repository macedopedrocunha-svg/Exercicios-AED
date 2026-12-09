#include <stdio.h>
#include "intercalacao.h"

int main(void)
{
    int a[8] = {1, 5, 8, 9, 2, 3, 4, 7};
    int comp;

    printf("EXERCICIO 5 - Merge(A, 0, 3, 7)\n\n");
    printf("A = ");
    imprime_vetor(a, 0, 7);
    printf("\n");
    comp = merge_trace(a, 0, 3, 7);
    printf("\nComparacoes feitas: %d\n", comp);
    printf("n - 1 = %d\n", 7);
    printf("Foram menos que n - 1 porque a metade direita acabou antes (o 7 saiu antes do 8 e do 9);\n");
    printf("quando uma metade se esgota, o restante da outra e copiado sem nenhuma comparacao.\n");
    return 0;
}
