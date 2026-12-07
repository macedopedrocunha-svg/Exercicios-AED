#ifndef ARVORE_H
#define ARVORE_H

typedef enum {
    VERMELHO,
    PRETO
} Cor;

typedef struct {
    int chave;
} Info;

typedef struct Nodo {
    Info info;
    Cor cor;
    struct Nodo *esq;
    struct Nodo *dir;
    struct Nodo *pai;
} Nodo;

typedef struct {
    Nodo *raiz;
    Nodo *nil;
    int modo;
    int rotacoes;
    int recoloracoes;
    int casoFinal;
    int subiu;
} Arvore;

Arvore *criaArvore();
void definirModo(Arvore *arvore, int modo);
int arvoreVazia(Arvore *arvore);
void inserir(Arvore *arvore, int chave);
int remover(Arvore *arvore, int chave);
int buscar(Arvore *arvore, int chave, Info *resultado);
void imprimirArvore(Arvore *arvore);
void imprimirArvoreMarcada(Arvore *arvore, Nodo **nos, const char **rotulos, int qtd);
void imprimirEmOrdem(Arvore *arvore);
int altura(Arvore *arvore);
int alturaNegra(Arvore *arvore);
int validar(Arvore *arvore);
void liberaArvore(Arvore *arvore);

#endif
