#include <stdio.h>
#include <string.h>
#include "arvgen.h"

void teste(const char *nome, ArvGen *a, const char *esperado) {
    char saida[128];
    int n = arv_largura(a, saida);
    int i;
    printf("%s\n    ", nome);
    arv_imprime(a);
    printf("\n    percurso em largura: ");
    for (i = 0; i < n; i++) {
        printf("%c ", saida[i]);
    }
    printf("\n    esperado: ");
    for (i = 0; esperado[i] != '\0'; i++) {
        printf("%c ", esperado[i]);
    }
    printf(" [%s]\n\n", strcmp(saida, esperado) == 0 ? "OK" : "FALHA");
}

int main() {
    ArvGen *a;
    ArvGen *b;
    ArvGen *c;
    ArvGen *d;
    ArvGen *e;

    teste("árvore vazia", NULL, "");

    a = arv_cria('a');
    teste("um único nó", a, "a");
    arv_libera(a);

    a = arv_cria('a');
    arv_insere(a, arv_cria('b'));
    arv_insere(a, arv_cria('c'));
    arv_insere(a, arv_cria('d'));
    teste("raiz com três filhos", a, "abcd");
    arv_libera(a);

    a = arv_cria('a');
    b = arv_cria('b');
    c = arv_cria('c');
    d = arv_cria('d');
    e = arv_cria('e');
    arv_insere(d, e);
    arv_insere(b, c);
    arv_insere(b, d);
    arv_insere(a, b);
    arv_insere(a, arv_cria('f'));
    arv_insere(a, arv_cria('g'));
    teste("três níveis (em profundidade seria a b c d e f g)", a, "abfgcde");
    arv_libera(a);

    a = arv_cria('a');
    b = arv_cria('b');
    c = arv_cria('c');
    arv_insere(b, c);
    arv_insere(a, b);
    teste("cadeia de três nós", a, "abc");
    arv_libera(a);

    a = arv_cria('a');
    b = arv_cria('b');
    c = arv_cria('c');
    d = arv_cria('d');
    arv_insere(b, arv_cria('x'));
    arv_insere(c, arv_cria('y'));
    arv_insere(c, arv_cria('z'));
    arv_insere(a, b);
    arv_insere(a, c);
    arv_insere(a, d);
    teste("filhos com subárvores em vários irmãos", a, "abcdxyz");
    arv_libera(a);

    return 0;
}
