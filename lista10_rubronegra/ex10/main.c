#include <stdio.h>
#include <stdlib.h>
#include "arvore.h"

int main() {
    Arvore *a;
    Arvore *b;
    int i;
    int k;
    int antes;
    int depois;
    int rot0;
    int rot;
    int maxIns = 0;
    int maxRem = 0;
    int invalidas = 0;
    int aumentosIns = 0;
    int reducoesIns = 0;
    int aumentosRem = 0;
    int reducoesRem = 0;
    int chaves[] = {10, 20, 30};
    int base[] = {40, 20, 60, 10, 30, 50, 70};

    printf("a) Por que o nó inserido é sempre vermelho?\n");
    printf("   Inserir um nó preto aumentaria em 1 a quantidade de nós pretos de todos os caminhos que passam por ele, quebrando a propriedade da altura negra em toda a árvore.\n");
    printf("   Inserir um nó vermelho não altera nenhuma contagem de pretos; no máximo cria dois vermelhos seguidos, problema local que os casos 1, 2 e 3 resolvem.\n\n");

    printf("b) Por que a remoção de um nó vermelho nunca exige correção?\n");
    printf("   Um nó vermelho não conta na altura negra, então nenhum caminho perde nó preto.\n");
    printf("   Seu pai e seus filhos são pretos, logo o filho que o substitui e o pai ficam pretos e não surgem dois vermelhos seguidos; a raiz também continua preta.\n\n");

    a = criaArvore();
    srand(2026);
    for (i = 0; i < 100000; i++) {
        k = rand() % 800;
        antes = alturaNegra(a);
        rot0 = a->rotacoes;
        if (buscar(a, k, NULL)) {
            remover(a, k);
            rot = a->rotacoes - rot0;
            if (rot > maxRem) {
                maxRem = rot;
            }
            depois = alturaNegra(a);
            if (depois > antes) {
                aumentosRem++;
            }
            if (depois < antes) {
                reducoesRem++;
            }
        } else {
            inserir(a, k);
            rot = a->rotacoes - rot0;
            if (rot > maxIns) {
                maxIns = rot;
            }
            depois = alturaNegra(a);
            if (depois > antes) {
                aumentosIns++;
            }
            if (depois < antes) {
                reducoesIns++;
            }
        }
        if (!validar(a)) {
            invalidas++;
        }
    }
    liberaArvore(a);

    printf("c) Quantas rotações, no máximo, numa inserção? E numa remoção?\n");
    printf("   Inserção: no máximo 2. O caso 1 só recolore e repete acima; os casos 2 e 3 rotacionam, e o caso 3 termina a correção (caso 2 + caso 3 = 2 rotações).\n");
    printf("   Remoção: no máximo 3. O caso 1 faz 1 rotação e leva ao caso 2, 3 ou 4; o caso 3 faz 1 rotação e leva ao caso 4; o caso 4 faz 1 rotação e termina (caso 1 + caso 3 + caso 4 = 3 rotações).\n");
    printf("   O caso 2 da remoção não rotaciona e sobe um nível, mas só repete enquanto x for preto, e qualquer rotação leva a um caso terminal.\n");
    printf("   Verificação com 100000 operações aleatórias: máximo observado na inserção = %d, na remoção = %d, árvores inválidas = %d\n\n", maxIns, maxRem, invalidas);

    printf("d) Em quais situações a altura negra da raiz aumenta? E em quais diminui?\n");
    printf("   Aumenta somente numa inserção: quando o caso 1 propaga até a raiz e ela, vermelha, é pintada de preto (todos os caminhos ganham um preto), ou ao inserir na árvore vazia.\n");
    printf("   Diminui somente numa remoção: quando o caso 2 propaga o preto extra até a raiz, que o descarta (todos os caminhos perdem um preto), ou ao remover o último nó.\n");
    printf("   Verificação com as mesmas operações: aumentos na inserção = %d, reduções na inserção = %d, aumentos na remoção = %d, reduções na remoção = %d\n\n",
           aumentosIns, reducoesIns, aumentosRem, reducoesRem);

    a = criaArvore();
    for (i = 0; i < 3; i++) {
        inserir(a, chaves[i]);
    }
    antes = alturaNegra(a);
    inserir(a, 40);
    depois = alturaNegra(a);
    printf("   Exemplo de aumento: inserir 10, 20, 30 e depois 40 -> altura negra %d para %d\n", antes, depois);
    liberaArvore(a);

    b = criaArvore();
    for (i = 0; i < 7; i++) {
        inserir(b, base[i]);
    }
    remover(b, 10);
    remover(b, 30);
    remover(b, 50);
    remover(b, 70);
    antes = alturaNegra(b);
    remover(b, 20);
    depois = alturaNegra(b);
    printf("   Exemplo de redução: árvore 40, 20, 60, 10, 30, 50, 70 removendo 10, 30, 50, 70 e depois 20 -> altura negra %d para %d\n", antes, depois);
    liberaArvore(b);

    return 0;
}
