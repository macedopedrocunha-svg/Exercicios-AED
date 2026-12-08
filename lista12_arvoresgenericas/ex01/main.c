#include <stdio.h>
#include "arvgen.h"

void teste(const char *nome, ArvGen *a, int esperado) {
    int obtido = arv_altura(a);
    printf("%-45s ", nome);
    arv_imprime(a);
    printf("\n    altura esperada: %d, obtida: %d  [%s]\n\n", esperado, obtido, obtido == esperado ? "OK" : "FALHA");
}

int main() {
    ArvGen *a;
    ArvGen *b;
    ArvGen *c;
    ArvGen *d;
    ArvGen *e;
    ArvGen *f;

    teste("árvore vazia", NULL, -1);

    a = arv_cria('a');
    teste("um único nó (folha)", a, 0);
    arv_libera(a);

    a = arv_cria('a');
    arv_insere(a, arv_cria('b'));
    arv_insere(a, arv_cria('c'));
    arv_insere(a, arv_cria('d'));
    teste("raiz com três folhas", a, 1);
    arv_libera(a);

    a = arv_cria('a');
    b = arv_cria('b');
    c = arv_cria('c');
    d = arv_cria('d');
    arv_insere(b, c);
    arv_insere(b, d);
    arv_insere(a, b);
    arv_insere(a, arv_cria('f'));
    teste("ramo mais profundo no primeiro filho", a, 2);
    arv_libera(a);

    a = arv_cria('a');
    arv_insere(a, arv_cria('b'));
    arv_insere(a, arv_cria('c'));
    d = arv_cria('d');
    e = arv_cria('e');
    f = arv_cria('f');
    arv_insere(e, f);
    arv_insere(d, e);
    arv_insere(a, d);
    teste("ramo mais profundo no último irmão", a, 3);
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
    teste("árvore com vários níveis", a, 3);
    arv_libera(a);

    return 0;
}
