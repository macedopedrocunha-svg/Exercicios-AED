#include <stdio.h>
#include "arvore.h"

Arvore *montar() {
    Arvore *a = criaArvore();
    int chaves[] = {50, 30, 70, 20, 40, 60, 80, 10};
    int i;
    for (i = 0; i < 8; i++) {
        inserir(a, chaves[i]);
    }
    return a;
}

void item(char letra, int chave, const char *explicacao) {
    Arvore *a = montar();
    int rot0;
    printf("==================== Item %c: remover %d ====================\n", letra, chave);
    printf("Árvore original:\n");
    imprimirArvore(a);
    printf("\n");
    definirModo(a, 1);
    rot0 = a->rotacoes;
    remover(a, chave);
    printf("Rotações realizadas: %d\n", a->rotacoes - rot0);
    printf("Por que não é necessária nenhuma rotação: %s\n", explicacao);
    printf("Válida: %d\n\n", validar(a));
    liberaArvore(a);
}

int main() {
    printf("Legenda: árvore girada 90 graus (filho direito acima, esquerdo abaixo).\n\n");
    item('a', 10,
         "o nó que sai fisicamente (10) é vermelho; remover um vermelho não muda a altura negra de nenhum caminho nem cria dois vermelhos seguidos.");
    item('b', 20,
         "o nó que sai fisicamente (20) é preto, mas o nó x que ocupa o seu lugar (10) é vermelho; pintar x de preto repõe o preto que saiu.");
    item('c', 50,
         "50 tem duas subárvores e o nó que sai fisicamente é o sucessor (60), que é vermelho; sua chave é copiada para o lugar de 50 e nenhum caminho perde um nó preto.");
    return 0;
}
