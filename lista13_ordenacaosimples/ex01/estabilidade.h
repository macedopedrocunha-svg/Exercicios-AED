#ifndef ESTABILIDADE_H
#define ESTABILIDADE_H

typedef struct {
    int chave;
    char rotulo;
    int ordem;
} Registro;

void bubbleRegistros(Registro *v, int n);
void selectionRegistros(Registro *v, int n, int trace);
void insertionRegistros(Registro *v, int n);
void shellRegistros(Registro *v, int n);
void imprimirRegistros(Registro *v, int n);
int ehEstavel(Registro *v, int n);

#endif
