#include <stdio.h>
#include "arvore.h"

void resumo(Arvore *a, int rot0, int rec0) {
    int rot = a->rotacoes - rot0;
    int rec = a->recoloracoes - rec0;
    if (rot == 0 && rec == 0) {
        printf("nenhuma correção");
    } else {
        printf("%d recoloração(ões), %d rotação(ões)", rec, rot);
    }
}

void inserirOp(Arvore *a, int chave) {
    int rot0 = a->rotacoes;
    int rec0 = a->recoloracoes;
    inserir(a, chave);
    printf("  inserir %d: ", chave);
    resumo(a, rot0, rec0);
    printf("\n");
}

void removerOp(Arvore *a, int chave) {
    int rot0 = a->rotacoes;
    int rec0 = a->recoloracoes;
    remover(a, chave);
    printf("  remover %d: ", chave);
    resumo(a, rot0, rec0);
    printf("\n");
}

void mostrar(Arvore *a) {
    printf("Árvore:\n");
    imprimirArvore(a);
    printf("Válida: %d\n\n", validar(a));
}

int main() {
    Arvore *a = criaArvore();
    int chaves[] = {50, 30, 70, 20, 40, 60, 80, 10};
    int i;

    printf("Legenda: árvore girada 90 graus (filho direito acima, esquerdo abaixo).\n\n");

    printf("Operação 1: inserir 50, 30, 70, 20, 40, 60, 80, 10\n");
    for (i = 0; i < 8; i++) {
        inserirOp(a, chaves[i]);
    }
    mostrar(a);

    printf("Operação 2: remover 70\n");
    removerOp(a, 70);
    mostrar(a);

    printf("Operação 3: inserir 65\n");
    inserirOp(a, 65);
    mostrar(a);

    printf("Operação 4: remover 30\n");
    removerOp(a, 30);
    mostrar(a);

    printf("Operação 5: inserir 35\n");
    inserirOp(a, 35);
    mostrar(a);

    printf("Operação 6: remover 50\n");
    removerOp(a, 50);
    mostrar(a);

    liberaArvore(a);
    return 0;
}
