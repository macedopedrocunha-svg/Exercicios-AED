#include <stdio.h>
#include "arvgen.h"

ArvGen *montar(char raiz, const char *filhos) {
    ArvGen *a = arv_cria(raiz);
    int i;
    for (i = 0; filhos[i] != '\0'; i++) {
        arv_insere(a, arv_cria(filhos[i]));
    }
    return a;
}

void teste(const char *nome, ArvGen *a, ArvGen *b, int esperado) {
    int obtido = igual(a, b);
    printf("%s\n", nome);
    printf("    A: ");
    arv_imprime(a);
    printf("\n    B: ");
    arv_imprime(b);
    printf("\n    esperado: %d, obtido: %d  [%s]\n\n", esperado, obtido, obtido == esperado ? "OK" : "FALHA");
}

int main() {
    ArvGen *a;
    ArvGen *b;
    ArvGen *c;
    ArvGen *d;

    teste("duas árvores vazias", NULL, NULL, 1);

    a = arv_cria('a');
    teste("uma vazia e uma com um nó", a, NULL, 0);
    arv_libera(a);

    a = arv_cria('a');
    b = arv_cria('a');
    teste("dois nós iguais", a, b, 1);
    arv_libera(a);
    arv_libera(b);

    a = arv_cria('a');
    b = arv_cria('b');
    teste("raízes diferentes", a, b, 0);
    arv_libera(a);
    arv_libera(b);

    a = montar('a', "bcd");
    b = montar('a', "bcd");
    teste("raiz com os mesmos filhos na mesma ordem", a, b, 1);
    arv_libera(a);
    arv_libera(b);

    a = montar('a', "bcd");
    b = montar('a', "bdc");
    teste("mesmos filhos em ordem diferente", a, b, 0);
    arv_libera(a);
    arv_libera(b);

    a = montar('a', "bc");
    b = montar('a', "bcd");
    teste("um filho a mais em B", a, b, 0);
    arv_libera(a);
    arv_libera(b);

    a = montar('a', "bcd");
    b = montar('a', "bc");
    teste("um filho a mais em A", a, b, 0);
    arv_libera(a);
    arv_libera(b);

    a = arv_cria('a');
    c = montar('b', "xy");
    arv_insere(a, c);
    arv_insere(a, arv_cria('f'));
    b = arv_cria('a');
    d = montar('b', "xy");
    arv_insere(b, d);
    arv_insere(b, arv_cria('f'));
    teste("árvores com dois níveis iguais", a, b, 1);
    arv_libera(a);
    arv_libera(b);

    a = arv_cria('a');
    c = montar('b', "xy");
    arv_insere(a, c);
    arv_insere(a, arv_cria('f'));
    b = arv_cria('a');
    d = montar('b', "xz");
    arv_insere(b, d);
    arv_insere(b, arv_cria('f'));
    teste("diferença em um neto", a, b, 0);
    arv_libera(a);
    arv_libera(b);

    return 0;
}
