#include <stdio.h>
#include <stdlib.h>
#include "heap.h"
#include "filas.h"

#define PRELOAD 2000
#define PARES 20000

void cenario(const char *nome, int niveis) {
    int total = PRELOAD + PARES;
    int *seq = (int *)malloc(sizeof(int) * total);
    int i;
    long ins;
    long rem;
    long antes;
    int valor;

    srand(1);
    for (i = 0; i < total; i++) {
        seq[i] = rand() % niveis;
    }

    printf("%s (%d níveis de prioridade, %d elementos iniciais, %d pares inserir/remover)\n", nome, niveis, PRELOAD, PARES);
    printf("Custo médio em passos elementares (comparações, trocas, deslocamentos e visitas):\n");

    {
        ListaNaoOrdenada *l = criaNaoOrdenada(PRELOAD + 10);
        for (i = 0; i < PRELOAD; i++) {
            inserirNaoOrdenada(l, seq[i]);
        }
        ins = 0;
        rem = 0;
        for (i = 0; i < PARES; i++) {
            antes = l->custo;
            inserirNaoOrdenada(l, seq[PRELOAD + i]);
            ins += l->custo - antes;
            antes = l->custo;
            removerNaoOrdenada(l);
            rem += l->custo - antes;
        }
        printf("  %-18s inserir: %10.1f   remover o maior: %10.1f\n", "lista não ordenada", (double)ins / PARES, (double)rem / PARES);
        liberaNaoOrdenada(l);
    }

    {
        ListaOrdenada *l = criaOrdenada(PRELOAD + 10);
        for (i = 0; i < PRELOAD; i++) {
            inserirOrdenada(l, seq[i]);
        }
        ins = 0;
        rem = 0;
        for (i = 0; i < PARES; i++) {
            antes = l->custo;
            inserirOrdenada(l, seq[PRELOAD + i]);
            ins += l->custo - antes;
            antes = l->custo;
            removerOrdenada(l);
            rem += l->custo - antes;
        }
        printf("  %-18s inserir: %10.1f   remover o maior: %10.1f\n", "lista ordenada", (double)ins / PARES, (double)rem / PARES);
        liberaOrdenada(l);
    }

    {
        MultiFilas *m = criaMultiFilas(niveis);
        for (i = 0; i < PRELOAD; i++) {
            inserirMultiFilas(m, seq[i]);
        }
        ins = 0;
        rem = 0;
        for (i = 0; i < PARES; i++) {
            antes = m->custo;
            inserirMultiFilas(m, seq[PRELOAD + i]);
            ins += m->custo - antes;
            antes = m->custo;
            removerMultiFilas(m);
            rem += m->custo - antes;
        }
        printf("  %-18s inserir: %10.1f   remover o maior: %10.1f\n", "múltiplas filas", (double)ins / PARES, (double)rem / PARES);
        liberaMultiFilas(m);
    }

    {
        Heap *h = criaHeap(PRELOAD + 10, MAX_HEAP);
        for (i = 0; i < PRELOAD; i++) {
            inserir(h, seq[i]);
        }
        ins = 0;
        rem = 0;
        for (i = 0; i < PARES; i++) {
            antes = h->comparacoes + h->trocas;
            inserir(h, seq[PRELOAD + i]);
            ins += h->comparacoes + h->trocas - antes;
            antes = h->comparacoes + h->trocas;
            removerRaiz(h, &valor);
            rem += h->comparacoes + h->trocas - antes;
        }
        printf("  %-18s inserir: %10.1f   remover o maior: %10.1f\n", "heap", (double)ins / PARES, (double)rem / PARES);
        liberaHeap(h);
    }
    printf("\n");
    free(seq);
}

int main() {
    printf("a) Custo de inserir e de remover o elemento de maior prioridade (n elementos, k níveis de prioridade)\n\n");
    printf("   Estrutura           Inserir      Remover o maior\n");
    printf("   lista não ordenada  O(1)         O(n)\n");
    printf("   lista ordenada      O(n)         O(1)\n");
    printf("   múltiplas filas     O(1)         O(k), O(1) quando k é fixo\n");
    printf("   heap                O(log n)     O(log n)\n\n");

    printf("b) Pronto-socorro com 5 níveis fixos de gravidade e muitas chegadas e atendimentos:\n");
    printf("   múltiplas filas. Com k = 5 fixo, inserir e remover custam O(1); cada nível é uma fila FIFO, então dentro da mesma gravidade vale a ordem de chegada.\n");
    printf("   O heap faria trabalho a mais (O(log n)) e ainda precisaria de um critério de desempate para manter a ordem de chegada.\n\n");
    printf("   Escalonador com milhares de prioridades diferentes:\n");
    printf("   heap. Com k grande, as múltiplas filas gastam O(k) para achar a fila não vazia de maior prioridade, e as listas gastam O(n) em uma das operações.\n");
    printf("   O heap garante O(log n) nas duas operações independentemente de k.\n\n");

    printf("Medição para conferir:\n\n");
    cenario("Cenário do pronto-socorro", 5);
    cenario("Cenário do escalonador", 5000);
    return 0;
}
