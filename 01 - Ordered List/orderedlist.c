/*
Integrante: Pedro Henrique Rocha Melo
1. Indique o(s) ponto(s) forte(s) e fraco(s) de uma lista ordenada, justificando-os.
    Forte: Caso seja necessário realizar várias buscas, a complexidade reduz de O(n) para O(logn) (da busca binária), ou seja, mais performatica.
    Fraco: A inserção e remoção de elementos pode ter performance ruim, já que pode envolver com frequência o deslocamento de muitos elementos

2. Descreva a estratégia utilizada para o aumento de memória quando o usuário deseja inserir mais itens que o alocado previamente
    Adicionei 50% a mais de "espaço" em relação ao maximo anterior. Mais especificamente int new_max = (list->max*1.5) + 1. Aqui o mais 1 evita um cenário onde 

    int list->max = 1;
    int new_max = (list->max*1.5) = 1 (o que seria um problema, já que nao iria realocar);
    
*/
#include <stdio.h>
#include<stdlib.h>
#include<limits.h>
#include "orderedlist.h"

t_ordered_list* create_list(int max) {
    if (max < 0) {
        return NULL;
    }

    t_ordered_list *list = malloc(sizeof(t_ordered_list));
    if (list == NULL) {
        return NULL;
    }

    list->max = max;
    list->n = 0;

    if (max > 0) {
        list->items = malloc(sizeof(int) * max);
        if (list->items == NULL) {
            free(list);
            return NULL;
        }
    } else {
        list->items = NULL;
    }

    return list;
}

void destroy_list(t_ordered_list *list) {
    if (list == NULL) {
        return;
    }
    free(list->items);
    free(list);
}

int size(t_ordered_list *list) {
    return list->n;
}

int is_empty(t_ordered_list *list) {
    return list->n == 0;
}

int clear(t_ordered_list *list){
    list->n = 0;

    return list->n;
}

int is_full(t_ordered_list *list) {
    return list->n == list->max;
}

int insert(t_ordered_list *list, int elem){
    if (list == NULL) {
        return -1;
    }

    if(is_full(list) ){
        int max_new = (list->max*1.5) + 1;
        int *ptemp = (int *) realloc(list->items, max_new*sizeof(int));
        if(!ptemp){
            printf("Erro de memória! Não se preocupe, seus dados foram perdidos.");
            return -1;
        } else{
            list->items = ptemp;
            list->max = max_new;
        }

    }

    if(is_empty(list) || elem >= list->items[list->n-1]){
        list->items[list->n] = elem;
        return ++list->n;
    } else{
        for(int i=0; i < list->n; i++){
            if(list->items[i] >= elem){
                int index  = i;

                for(int j=list->n ; j > index; j--){
                    list->items[j] = list->items[j-1];
                };

                list->items[index] = elem;

                return ++list->n;
            }
        }
        return -1;
    }
}

int get(t_ordered_list *list, int index){
    if(index < 0 || index >= list->n){
        return INT_MAX;
    }

    return list->items[index];
}

int count(t_ordered_list *list, int element){
    int counter = 0;
    int index = index_of(list,element);
    if(index == -1){
        return counter;
    }
    for (int i = index; i < list->n; i++){
        if(list->items[i] != element){
            return counter;
        }
        counter++;
    }
    return counter;
}

int search(t_ordered_list *list, int element){
    if(index_of(list,element) == -1){
        return 0;
    } else{
        return 1;
    }
}

t_ordered_list* merge(t_ordered_list* list1,t_ordered_list* list2){
    if (list1 == NULL || list2 == NULL) {
        return NULL;
    }

    int new_max = list1->max + list2->max;
    t_ordered_list *new_list = create_list(new_max);
    if (new_list == NULL) {
        return NULL;
    }

    int index_list1 = 0;
    int index_list2 = 0;

    for(int i=0;i< list1->n + list2->n;i++){
        if(index_list1 == list1->n || index_list2 == list2->n){
            if(index_list1 == list1->n){
                new_list->items[new_list->n++] = list2->items[index_list2++];
            }else{
                new_list->items[new_list->n++] = list1->items[index_list1++];
            }
        }else{
        if(list1->items[index_list1] <= list2->items[index_list2]){
            new_list->items[new_list->n++] = list1->items[index_list1++];
        }else{
            new_list->items[new_list->n++] = list2->items[index_list2++];
        }}
    }

    return new_list;

}

int equals(t_ordered_list* list1,t_ordered_list* list2){
    if(list1->n != list2->n){
        return 0;
    } else{
        for(int i=0;i<list1->n;i++){
            if(list1->items[i] != list2->items[i]){
                return 0;
            }
        }
        return 1;
    }
}

int index_of(t_ordered_list *list, int element){
    if (list == NULL || is_empty(list)) {
        return -1;
    }

    int index_start = 0;
    int index_end = list->n - 1;
    int result = -1;

    while (index_start <= index_end) {
        int index_search = index_start + (index_end - index_start) / 2;

        if (list->items[index_search] == element) {
            result = index_search;
            index_end = index_search - 1;
        } else if (list->items[index_search] > element) {
            index_end = index_search - 1;
        } else {
            index_start = index_search + 1;
        }
    }

    return result;
}

int remove_by_index(t_ordered_list *list, int index){
    if(list == NULL || index >= list->n || index < 0){
        return -1;
    }

    for(int i=index; i < list->n - 1; i++){
        list->items[i] = list->items[i+1];
    }

    return --list->n; //retorna o novo tamanho da lista
}

int remove_by_element(t_ordered_list *list, int element){
    int index_of_element = index_of(list,element);

    return remove_by_index(list,index_of_element);
}

void print_ordered_list(t_ordered_list *list) {
    printf("[");
    for (int i = 0; i < list->n; i++) {
        printf("%d ", list->items[i]);
    }
    printf("]\n");

}