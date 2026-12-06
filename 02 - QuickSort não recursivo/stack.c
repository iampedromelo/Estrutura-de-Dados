#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

t_stack* create_stack(int max) {
    if (max <= 0) {
        return NULL;
    }

    t_stack *stack = malloc(sizeof(t_stack));
    if (stack == NULL) {
        return NULL;
    }

    stack->max = max;
    stack->top_index = -1;
    stack->items = malloc(sizeof(int) * max);
    if (stack->items == NULL) {
        free(stack);
        return NULL;
    }

    return stack;
}

void destroy(t_stack *stack) {
    if (stack == NULL) {
        return;
    }
    free(stack->items);
    free(stack);
}

int is_empty(t_stack *stack) {
    if (stack == NULL) {
        return 1;
    }
    return stack->top_index < 0;
}

int is_full(t_stack *stack) {
    if (stack == NULL) {
        return 1;
    }
    return stack->top_index >= (stack->max - 1);
}

int push(t_stack *stack, int elem) {
    if (stack == NULL || is_full(stack)) {
        return 0;
    }
    stack->items[++(stack->top_index)] = elem;

    return 1;
}

int pop(t_stack *stack, int *elem_return) {
    if (stack == NULL || elem_return == NULL || is_empty(stack)) {
        return 0;
    }
    *elem_return = stack->items[stack->top_index--];

    return 1;
}

int top(t_stack *stack, int *elem_return) {
    if (stack == NULL || elem_return == NULL || is_empty(stack)) {
        return 0;
    }
    *elem_return = stack->items[stack->top_index];

    return 1;
}

void clear(t_stack *stack) {
    if (stack == NULL) {
        return;
    }
    stack->top_index = -1;
}

int size(t_stack *stack) {
    if (stack == NULL) {
        return 0;
    }
    return stack->top_index + 1;
}

void print(t_stack *stack) {
    if (stack == NULL) {
        return;
    }
    printf("----- \n");
    for (int i = stack->top_index; i >= 0; i--) {
        printf("%d \n", stack->items[i]);
    }
    printf("----- \n");
}
