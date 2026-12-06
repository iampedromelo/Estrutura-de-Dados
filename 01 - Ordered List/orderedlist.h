#ifndef ORDEREDLIST_H
#define ORDEREDLIST_H

/*

[OK] insert(element): Insere o elemento “element” ordenadamente na lista.
[OK] remove_by_index(index): Remove o elemento da lista que está na posição “index”.
[OK] remove_by_element(element): Remove a primeira aparição do elemento “element” na lista.
[OK] search(element): Busca o element “element” na lista
[OK] index_of(element): Retornar o primeiro índice de “element” na lista.
[OK] get(index): Retorna o elemento que está na posição “index” da lista.
[OK] count(element): Retorna a quantidade de vezes que o elemento “element” aparece na lista.
[OK] size(): Retorna o número de elementos presentes na lista.
[OK] merge(L1, L2): Retorna uma nova lista ordenada com todos os elementos de L1 e L2
[OK] equals(L1, L2): Verifica se L1 e L2 são iguais
[OK] is_empty(): Verifica se a lista está vazia.
[OK] clear(): torna a lista vazia
[OK] destroy(list): remove lista (libera memória)

*/

typedef struct {
    int max;
    int n;
    int *items;    
} t_ordered_list;


t_ordered_list* create_list(int max);
int insert(t_ordered_list *list, int elem);
int remove_by_index(t_ordered_list *list, int index);
int remove_by_element(t_ordered_list *list, int element);
int search(t_ordered_list *list, int element);
int index_of(t_ordered_list *list, int element);
int get(t_ordered_list *list, int index);
int count(t_ordered_list *list, int element);
int size(t_ordered_list *list);
t_ordered_list* merge(t_ordered_list* list1,t_ordered_list* list2);
int equals(t_ordered_list* list1,t_ordered_list* list2);
int is_empty(t_ordered_list *list);
int clear(t_ordered_list *list);
void destroy_list(t_ordered_list *list);
void print_ordered_list(t_ordered_list *list);


#endif
