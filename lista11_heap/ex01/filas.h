#ifndef FILAS_H
#define FILAS_H

typedef struct {
    int *v;
    int n;
    int cap;
    long custo;
} ListaNaoOrdenada;

typedef struct {
    int *v;
    int n;
    int cap;
    long custo;
} ListaOrdenada;

typedef struct NoFila {
    int valor;
    struct NoFila *prox;
} NoFila;

typedef struct {
    NoFila **ini;
    NoFila **fim;
    int niveis;
    int total;
    long custo;
} MultiFilas;

ListaNaoOrdenada *criaNaoOrdenada(int cap);
void inserirNaoOrdenada(ListaNaoOrdenada *l, int valor);
int removerNaoOrdenada(ListaNaoOrdenada *l);
void liberaNaoOrdenada(ListaNaoOrdenada *l);

ListaOrdenada *criaOrdenada(int cap);
void inserirOrdenada(ListaOrdenada *l, int valor);
int removerOrdenada(ListaOrdenada *l);
void liberaOrdenada(ListaOrdenada *l);

MultiFilas *criaMultiFilas(int niveis);
void inserirMultiFilas(MultiFilas *m, int valor);
int removerMultiFilas(MultiFilas *m);
void liberaMultiFilas(MultiFilas *m);

#endif
