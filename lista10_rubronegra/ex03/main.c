#include <stdio.h>
#include "arvore.h"
#include "avl.h"

void item(char letra, int *chaves, int n) {
    Arvore *a = criaArvore();
    NoAvl *avl = NULL;
    int rotAvl = 0;
    int i;

    printf("==================== Item %c ====================\n", letra);
    definirModo(a, 2);
    for (i = 0; i < n; i++) {
        printf("Inserir %d\n", chaves[i]);
        inserir(a, chaves[i]);
        avl = inserirAvl(avl, chaves[i], &rotAvl);
    }

    printf("Árvore rubro-negra final:\n");
    imprimirArvore(a);
    printf("\n");
    printf("Comparação (altura em número de níveis; rotação dupla da AVL conta como 2):\n");
    printf("  Rubro-negra: altura %d, altura negra %d, rotações %d, mudanças de cor %d\n",
           altura(a), alturaNegra(a), a->rotacoes, a->recoloracoes);
    printf("  AVL:         altura %d, rotações %d\n\n", alturaAvl(avl), rotAvl);

    liberaArvore(a);
    liberaAvl(avl);
}

int main() {
    int a[] = {10, 20, 30, 40, 50, 60, 70};
    int b[] = {70, 60, 50, 40, 30, 20, 10};

    printf("Legenda: árvore girada 90 graus (filho direito acima, esquerdo abaixo).\n\n");
    item('a', a, 7);
    item('b', b, 7);
    return 0;
}
