#ifndef ARVGEN_H
#define ARVGEN_H

typedef struct ArvGen {
    char info;
    struct ArvGen *prim;
    struct ArvGen *prox;
} ArvGen;

ArvGen *arv_cria(char c);
void arv_insere(ArvGen *a, ArvGen *f);
void arv_imprime(ArvGen *a);
void arv_libera(ArvGen *a);
int arv_largura(ArvGen *a, char *saida);

#endif
