#include <stdio.h>
#include "arvgen.h"

void teste(const char *nome, ArvGen *a, int esperado) {
    int obtido = arv_conta_nos(a);
    printf("%-35s ", nome);
    arv_imprime(a);
    printf("\n    nós esperados: %d, obtidos: %d  [%s]\n\n", esperado, obtido, obtido == esperado ? "OK" : "FALHA");
}

int main() {
    ArvGen *a;
    ArvGen *b;
    ArvGen *c;
    ArvGen *d;
    ArvGen *e;

    teste("árvore vazia", NULL, 0);

    a = arv_cria('a');
    teste("um único nó", a, 1);
    arv_libera(a);

    a = arv_cria('a');
    arv_insere(a, arv_cria('b'));
    arv_insere(a, arv_cria('c'));
    arv_insere(a, arv_cria('d'));
    teste("raiz com três filhos", a, 4);
    arv_libera(a);

    a = arv_cria('a');
    b = arv_cria('b');
    arv_insere(b, arv_cria('c'));
    arv_insere(b, arv_cria('d'));
    arv_insere(a, b);
    arv_insere(a, arv_cria('f'));
    teste("dois níveis", a, 5);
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
    teste("três níveis", a, 7);
    arv_libera(a);

    a = arv_cria('a');
    b = arv_cria('b');
    c = arv_cria('c');
    arv_insere(b, c);
    arv_insere(a, b);
    teste("cadeia de três nós", a, 3);
    arv_libera(a);

    return 0;
}
