#ifndef ORDENACAO_H
#define ORDENACAO_H

#define MAX_NIVEIS 32

typedef struct {
    long comparacoes;
    long intercalacoes[MAX_NIVEIS];
    long elementos[MAX_NIVEIS];
    int niveis;
} EstatMerge;

typedef enum { PIVO_PRIMEIRO, PIVO_MEDIANA3 } EstrategiaPivo;

EstatMerge merge_sort_niveis(int *v, int n);
long quick_sort_comparacoes(int *v, int n, EstrategiaPivo e);

#endif
