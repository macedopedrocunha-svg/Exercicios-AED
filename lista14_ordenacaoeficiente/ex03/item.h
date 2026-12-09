#ifndef ITEM_H
#define ITEM_H

typedef struct {
    int chave;
    char id;
} Item;

void merge_sort_itens(Item *v, int n, int estavel);
void quick_sort_itens(Item *v, int n);
void imprime_itens(const Item *v, int n);

#endif
