#ifndef ORDENACAO_H
#define ORDENACAO_H

#define MAX_N 64
#define MAX_SNAP 64

typedef struct {
    long comparacoes;
    long trocas;
    long deslocamentos;
    int modo;
    int qtdSnap;
    int n;
    int snap[MAX_SNAP][MAX_N];
    long compPasso[MAX_SNAP];
    long trocPasso[MAX_SNAP];
    long deslPasso[MAX_SNAP];
    int minIdx[MAX_SNAP];
} Estat;

void iniciarEstat(Estat *e, int modo);
void bubbleSortIngenuo(int *v, int n, Estat *e);
void bubbleSort(int *v, int n, Estat *e);
void bubbleSortFlag(int *v, int n, Estat *e);
void selectionSort(int *v, int n, Estat *e);
void insertionSort(int *v, int n, Estat *e);
void shellSort(int *v, int n, Estat *e);
void inserirOrdenado(int *v, int *n, int x, Estat *e);
void imprimirVetor(int *v, int n);
void imprimirLinha(int *v, int n);
int estaOrdenado(int *v, int n);

#endif
