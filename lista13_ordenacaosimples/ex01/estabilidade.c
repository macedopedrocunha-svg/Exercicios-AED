#include <stdio.h>
#include "estabilidade.h"

void imprimirRegistros(Registro *v, int n) {
    int i;
    printf("[");
    for (i = 0; i < n; i++) {
        printf("%d%c", v[i].chave, v[i].rotulo);
        if (i < n - 1) {
            printf(", ");
        }
    }
    printf("]");
}

int ehEstavel(Registro *v, int n) {
    int i;
    for (i = 1; i < n; i++) {
        if (v[i - 1].chave == v[i].chave && v[i - 1].ordem > v[i].ordem) {
            return 0;
        }
    }
    return 1;
}

void bubbleRegistros(Registro *v, int n) {
    int i;
    int j;
    Registro aux;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (v[j].chave > v[j + 1].chave) {
                aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
            }
        }
    }
}

void selectionRegistros(Registro *v, int n, int trace) {
    int i;
    int j;
    int min;
    Registro aux;
    for (i = 0; i < n - 1; i++) {
        min = i;
        for (j = i + 1; j < n; j++) {
            if (v[j].chave < v[min].chave) {
                min = j;
            }
        }
        if (trace) {
            printf("  i = %d: menor = posição %d (%d%c), troca com a posição %d (%d%c)\n",
                   i, min, v[min].chave, v[min].rotulo, i, v[i].chave, v[i].rotulo);
        }
        aux = v[i];
        v[i] = v[min];
        v[min] = aux;
        if (trace) {
            printf("    vetor: ");
            imprimirRegistros(v, n);
            printf("\n");
        }
    }
}

void insertionRegistros(Registro *v, int n) {
    int i;
    int j;
    Registro x;
    for (j = 1; j < n; j++) {
        x = v[j];
        i = j - 1;
        while (i >= 0 && v[i].chave > x.chave) {
            v[i + 1] = v[i];
            i--;
        }
        v[i + 1] = x;
    }
}

void shellRegistros(Registro *v, int n) {
    int h;
    int i;
    int j;
    Registro x;
    for (h = n / 2; h > 0; h = h / 2) {
        for (i = h; i < n; i++) {
            x = v[i];
            j = i;
            while (j >= h && v[j - h].chave > x.chave) {
                v[j] = v[j - h];
                j -= h;
            }
            v[j] = x;
        }
    }
}
