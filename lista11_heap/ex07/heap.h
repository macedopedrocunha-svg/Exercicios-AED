#ifndef HEAP_H
#define HEAP_H

#define MAX_HEAP 1
#define MIN_HEAP 0

typedef struct {
    int *v;
    int n;
    int cap;
    int tipo;
    int modo;
    long trocas;
    long comparacoes;
} Heap;

Heap *criaHeap(int cap, int tipo);
Heap *criaHeapDeVetor(int *v, int n, int tipo);
void definirModo(Heap *h, int modo);
int heapVazio(Heap *h);
int indicePai(int i);
int indiceEsq(int i);
int indiceDir(int i);
int inserir(Heap *h, int valor);
int removerRaiz(Heap *h, int *valor);
int verificarVetor(int *v, int n, int tipo, int *iPai, int *iFilho);
void imprimirVetor(Heap *h);
void imprimirVetorBruto(int *v, int n);
void imprimirArvore(Heap *h);
void liberaHeap(Heap *h);

#endif
