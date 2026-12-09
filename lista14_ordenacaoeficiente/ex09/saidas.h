#ifndef SAIDAS_H
#define SAIDAS_H

#define MAX_LINHAS 16
#define TAM_LINHA 64

typedef struct {
    char linha[MAX_LINHAS][TAM_LINHA];
    int n;
} Saida;

void saida_insertion(const int *v, int n, Saida *s);
void saida_merge(const int *v, int n, Saida *s);
void saida_quick(const int *v, int n, Saida *s);
int saida_confere(const Saida *s, const char *const *esperado, int n);

#endif
