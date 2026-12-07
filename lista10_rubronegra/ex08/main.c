#include <stdio.h>
#include "arvore.h"

int main() {
    Arvore *a = criaArvore();
    int chaves[] = {11, 2, 14, 1, 7, 13, 15, 5, 8, 4};
    int remocoes[] = {1, 8, 5};
    int i;

    printf("Legenda: árvore girada 90 graus (filho direito acima, esquerdo abaixo).\n\n");
    for (i = 0; i < 10; i++) {
        inserir(a, chaves[i]);
    }
    printf("Árvore montada:\n");
    imprimirArvore(a);
    printf("\n");

    definirModo(a, 1);
    for (i = 0; i < 3; i++) {
        remover(a, remocoes[i]);
        printf("Caso final aplicado: %d\n", a->casoFinal);
        printf("Válida: %d\n", validar(a));
        printf("--------------------------------------------------\n");
    }

    liberaArvore(a);
    return 0;
}
