#include <stdio.h>
#include "arvore.h"

void item(char letra, int *chaves, int n) {
    Arvore *a = criaArvore();
    int i;
    definirModo(a, 1);
    printf("==================== Item %c ====================\n", letra);
    for (i = 0; i < n; i++) {
        inserir(a, chaves[i]);
        printf("--------------------------------------------------\n");
    }
    printf("Válida: %d\n\n", validar(a));
    liberaArvore(a);
}

int main() {
    int a[] = {10, 20, 30};
    int b[] = {30, 20, 10};
    int c[] = {10, 30, 20};
    int d[] = {30, 10, 20};
    int e[] = {20, 10, 30, 5};

    printf("Legenda: árvore girada 90 graus (filho direito acima, esquerdo abaixo).\n\n");
    item('a', a, 3);
    item('b', b, 3);
    item('c', c, 3);
    item('d', d, 3);
    item('e', e, 4);
    return 0;
}
