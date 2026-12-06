/*
Integrante: Pedro Henrique Rocha Melo
 Discussão sobre o uso da pilha e a estratégia de limitação de espaço O(log n):

 1. Por qual motivo deve-se usar uma pilha?
    No QuickSort recursivo, a própria pilha de chamadas (Call Stack) guarda os
    limites dos subvetores pendentes. Na versão não recursiva, usamos uma pilha
    explícita (LIFO) para armazenar os índices de início e fim de cada partição
    que ainda precisa ser ordenada.

 2. A estratégia faz sentido? Ela foi implementada?
    Sim, faz total sentido e foi implementada neste código.
    Ao verificar o tamanho das duas partições geradas e empilhar primeiro a
    partição MAIOR e por último a MENOR, a política LIFO garante que a menor
    partição (no máximo metade do subvetor atual) seja desempilhada e resolvida
    primeiro. Isso limita o tamanho máximo da pilha a O(log n), evitando que ela
    cresça até O(n) no pior caso.
 */

#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int *array, int low, int high) {
    int pivot = array[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (array[j] <= pivot) {
            i++;
            swap(&array[i], &array[j]);
        }
    }

    swap(&array[i + 1], &array[high]);
    return i + 1;
}

int calculate_stack_size(int n) {
    int log_n = 0;
    while (n > 1) {
        n = n / 2;
        log_n++;
    }
    return 2 * (log_n + 1);
}

void quicksort(int *array, int n) {
    if (n <= 1) {
        return;
    }

    t_stack *stack = create_stack(calculate_stack_size(n));

    push(stack, 0);
    push(stack, n - 1);

    int low;
    int high;
    while (!is_empty(stack)) {
        pop(stack, &high);
        pop(stack, &low);

        int pivot_index = partition(array, low, high);

        int left_size = pivot_index - low;
        int right_size = high - pivot_index;

        if (left_size > 1 && right_size > 1) {
            if (left_size >= right_size) {
                push(stack, low);
                push(stack, pivot_index - 1);

                push(stack, pivot_index + 1);
                push(stack, high);
            } else {
                push(stack, pivot_index + 1);
                push(stack, high);

                push(stack, low);
                push(stack, pivot_index - 1);
            }
        } else if (left_size > 1) {
            push(stack, low);
            push(stack, pivot_index - 1);
        } else if (right_size > 1) {
            push(stack, pivot_index + 1);
            push(stack, high);
        }
    }

    destroy(stack);
}

void print_array(int *array, int n) {
    printf("[ ");
    for (int i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("]\n");
}

int main() {
    int v1[] = {5, 2, 8, 1, 0, 3};
    int n1 = 6;
    printf("Cenário 1 (Exemplo do enunciado):\n");
    printf("Inicial:  ");
    print_array(v1, n1);
    quicksort(v1, n1);
    printf("Ordenado: ");
    print_array(v1, n1);
    printf("\n");

    int v2[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    int n2 = 10;
    printf("Cenário 2 (Ordem decrescente / pior caso):\n");
    printf("Inicial:  ");
    print_array(v2, n2);
    quicksort(v2, n2);
    printf("Ordenado: ");
    print_array(v2, n2);
    printf("\n");

    int v3[] = {4, -2, 7, 4, 0, -5, 2, -2};
    int n3 = 8;
    printf("Cenário 3 (Repetidos e negativos):\n");
    printf("Inicial:  ");
    print_array(v3, n3);
    quicksort(v3, n3);
    printf("Ordenado: ");
    print_array(v3, n3);
    printf("\n");

    int v4[] = {1, 2, 3, 4, 5};
    int n4 = 5;
    printf("Cenário 4 (Já ordenado):\n");
    printf("Inicial:  ");
    print_array(v4, n4);
    quicksort(v4, n4);
    printf("Ordenado: ");
    print_array(v4, n4);

    return 0;
}
