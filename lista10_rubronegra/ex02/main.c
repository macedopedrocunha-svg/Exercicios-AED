#include <stdio.h>
#include "arvore.h"

Arvore *montarBase() {
    Arvore *a = criaArvore();
    int chaves[] = {40, 20, 60, 10, 30, 50, 70};
    int i;
    for (i = 0; i < 7; i++) {
        inserir(a, chaves[i]);
    }
    return a;
}

void relatorio(Arvore *a) {
    printf("  Resposta: a correção subiu pela árvore? ");
    if (a->subiu > 0) {
        printf("sim (caso 1 aplicado %d vez(es))\n", a->subiu);
    } else {
        printf("não\n");
    }
    printf("  Resposta: caso que terminou a correção: ");
    if (a->casoFinal == 0) {
        printf("nenhum (pai preto, sem correção)\n");
    } else {
        printf("caso %d\n", a->casoFinal);
    }
}

void item(char letra, int *chaves, int n) {
    Arvore *a = montarBase();
    int i;
    printf("==================== Item %c ====================\n", letra);
    printf("Árvore base:\n");
    imprimirArvore(a);
    printf("\n");
    definirModo(a, 1);
    for (i = 0; i < n; i++) {
        inserir(a, chaves[i]);
        relatorio(a);
        printf("--------------------------------------------------\n");
    }
    printf("Válida: %d\n\n", validar(a));
    liberaArvore(a);
}

int main() {
    int a[] = {5, 15, 3};
    int b[] = {25, 35, 33};
    int c[] = {80, 90, 85};
    int d[] = {45, 55, 52};

    printf("Legenda: árvore girada 90 graus (filho direito acima, esquerdo abaixo).\n\n");
    item('a', a, 3);
    item('b', b, 3);
    item('c', c, 3);
    item('d', d, 3);
    return 0;
}
