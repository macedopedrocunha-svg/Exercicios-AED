#ifndef DC_H
#define DC_H

typedef struct {
    long dividir;
    long combinar;
    long chamadas;
} Custo;

Custo merge_sort_custo(int *v, int n);
Custo quick_sort_custo(int *v, int n);
int busca_binaria_passos(const int *v, int n, int x);

#endif
