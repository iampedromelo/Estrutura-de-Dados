// Pedro Henrique Rocha Melo
#include <stdio.h>
#include<stdlib.h>
#include "orderedlist.h"

int main(){

    t_ordered_list *list;

    list = create_list(7);
    insert(list,5);
    print_ordered_list(list);
    insert(list,3);
    print_ordered_list(list);
    insert(list,4);
    insert(list,10);
    insert(list,2);
    print_ordered_list(list);
    remove_by_index(list,2);
    print_ordered_list(list);
    clear(list);
    print_ordered_list(list);
    insert(list,5);
    insert(list,5);
    insert(list,5);
    insert(list,3);
    insert(list,10);
    insert(list,2);
    print_ordered_list(list);
    printf("O elemento 5 existe no vetor? %d \n",search(list,5));
    printf("O elemento 15 xiste no vetor? %d \n",search(list,15));
    printf("O elemento do indice 2: %d \n",get(list,2));
    printf("O elemento do indice 10: %d \n",get(list,10));
    printf("A quantidade de 5 é: %d \n", count(list,5));
    printf("A quantidade de 1 é: %d \n", count(list,1));
    printf("O tamanho da lista é: %d \n", size(list));


    t_ordered_list *list2;
    list2 = create_list(7);
    insert(list2,1);
    insert(list2,4);
    insert(list2,4);
    insert(list2,9);
    insert(list2,11);
    insert(list2,2);

    printf("lista 1: ");
    print_ordered_list(list);
    printf("lista 2: ");
    print_ordered_list(list2);

    t_ordered_list *list_merged;
    printf("Mergear a lista 1 e lista 2: ");
    list_merged = merge(list,list2);
    print_ordered_list(list_merged);

    printf("AS lista são iguais? %d \n", equals(list,list2));

    t_ordered_list *list3;
    list3 = create_list(7);
    insert(list3,1);
    insert(list3,4);
    insert(list3,4);
    insert(list3,9);
    insert(list3,11);
    insert(list3,2);
    printf("lista 3: ");
    print_ordered_list(list3);

    printf("AS lista 2 e 3 são iguais? %d \n", equals(list3,list2));


    //usando realloc
    t_ordered_list *list4;
    list4 = create_list(3);
    insert(list4,1);
    insert(list4,4);
    insert(list4,4);
    print_ordered_list(list4);
    insert(list4,9);
    insert(list4,11);
    insert(list4,2);
    print_ordered_list(list4);

    destroy_list(list);
    destroy_list(list2);
    destroy_list(list_merged);
    destroy_list(list3);
    destroy_list(list4);

    return 0;
}