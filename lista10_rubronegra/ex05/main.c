#include <stdio.h>
#include "arvore.h"

void item(char letra, int *chaves, int n, int remover_chave) {
    Arvore *a = criaArvore();
    int i;
    printf("==================== Item %c ====================\n", letra);
    for (i = 0; i < n; i++) {
        inserir(a, chaves[i]);
    }
    printf("Árvore montada:\n");
    imprimirArvore(a);
    printf("\n");
    definirModo(a, 1);
    remover(a, remover_chave);
    printf("Válida: %d\n\n", validar(a));
    liberaArvore(a);
}

int main() {
    int a[] = {20, 10, 40, 50};
    int b[] = {20, 10, 40, 30};
    int c[] = {50, 30, 70, 20, 40, 60, 80, 10};

    printf("Legenda: árvore girada 90 graus (filho direito acima, esquerdo abaixo).\n\n");
    item('a', a, 4, 10);
    item('b', b, 4, 10);
    printf("Por que no item b uma única rotação não é suficiente: o filho distante de w é NIL (preto) e o vermelho é o filho próximo (30).\n");
    printf("Rotacionar apenas em P deixaria o vermelho do lado errado e o preto extra de x sem onde ser absorvido.\n");
    printf("O caso 3 rotaciona primeiro em w para transformar o filho próximo em distante; só então o caso 4 rotaciona em P e termina a correção.\n\n");
    item('c', c, 8, 40);
    return 0;
}
