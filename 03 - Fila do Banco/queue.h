#ifndef QUEUE_H
#define QUEUE_H

typedef struct {
    int max;
    int begin_index;
    int end_index;
    int size;
    char **items;
} t_queue;

t_queue* create_queue(int max);
void destroy_queue(t_queue *queue);
int is_full(t_queue *queue);
int is_empty(t_queue *queue);
int in(t_queue *queue, char *elem);
int out(t_queue *queue, char **elem_return);

#endif
