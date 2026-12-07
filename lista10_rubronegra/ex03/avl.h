#ifndef AVL_H
#define AVL_H

typedef struct NoAvl {
    int chave;
    int h;
    struct NoAvl *esq;
    struct NoAvl *dir;
} NoAvl;

NoAvl *inserirAvl(NoAvl *raiz, int chave, int *rotacoes);
int alturaAvl(NoAvl *raiz);
void liberaAvl(NoAvl *raiz);

#endif
