#ifndef STACK_H
#define STACK_H

typedef struct {
    int max;
    int top_index;
    int *items;
} t_stack;

t_stack* create_stack(int max);
int push(t_stack *stack, int elem);
int pop(t_stack *stack, int *elem_return);
int top(t_stack *stack, int *elem_return);
void destroy(t_stack *stack);
void clear(t_stack *stack);
int is_empty(t_stack *stack);
int is_full(t_stack *stack);
int size(t_stack *stack);
void print(t_stack *stack);

#endif
