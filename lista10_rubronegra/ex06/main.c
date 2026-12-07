#include <stdio.h>
#include "arvore.h"

int main() {
    Arvore *a = criaArvore();
    int chaves[] = {10, 20, 30, 40, 50, 60, 70};
    int i;

    printf("Legenda: árvore girada 90 graus (filho direito acima, esquerdo abaixo).\n\n");
    for (i = 0; i < 7; i++) {
        inserir(a, chaves[i]);
    }
    printf("Árvore montada:\n");
    imprimirArvore(a);
    printf("\n");

    definirModo(a, 1);
    remover(a, 10);

    printf("Válida: %d\n\n", validar(a));
    printf("Qual é a cor do irmão w logo após a remoção? Vermelho (w = 40).\n");
    printf("Quem passa a ser o irmão de x depois do primeiro ajuste? O nó 30, que é preto, com dois filhos NIL pretos.\n");
    printf("Por que a correção termina em seguida? O caso 2 pinta w de vermelho e passa o preto extra para P (20), que é vermelho; x vermelho é pintado de preto e o preto extra é absorvido.\n");

    liberaArvore(a);
    return 0;
}
