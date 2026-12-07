#include <stdio.h>
#include "arvore.h"

int main() {
    Arvore *a = criaArvore();
    int chaves[] = {40, 20, 60, 10, 30, 50, 70};
    int remocoes[] = {10, 30, 50, 70};
    int i;
    int antes;
    int depois;

    printf("Legenda: árvore girada 90 graus (filho direito acima, esquerdo abaixo).\n");
    printf("Altura negra = número de nós pretos de um caminho da raiz até NIL, contando a raiz.\n\n");
    for (i = 0; i < 7; i++) {
        inserir(a, chaves[i]);
    }
    printf("Árvore montada (altura negra %d):\n", alturaNegra(a));
    imprimirArvore(a);
    printf("\n");

    definirModo(a, 1);
    for (i = 0; i < 4; i++) {
        remover(a, remocoes[i]);
        printf("--------------------------------------------------\n");
    }

    antes = alturaNegra(a);
    printf("Altura negra da raiz antes da remoção de 20: %d\n\n", antes);
    remover(a, 20);
    depois = alturaNegra(a);
    printf("Altura negra da raiz depois da remoção de 20: %d\n", depois);
    printf("Válida: %d\n\n", validar(a));
    printf("Por que a propagação do preto extra parou? O caso 2 foi aplicado e o preto extra subiu de x para P (40), que é a raiz; a raiz não tem pai para propagar, então o preto extra é descartado e a altura negra de todos os caminhos diminui em 1.\n");

    liberaArvore(a);
    return 0;
}
