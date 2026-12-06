#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

t_queue* create_queue(int max) {
    if (max <= 0) {
        return NULL;
    }

    t_queue *queue = malloc(sizeof(t_queue));
    if (queue == NULL) {
        return NULL;
    }

    queue->max = max;
    queue->begin_index = 0;
    queue->end_index = 0;
    queue->size = 0;
    queue->items = malloc(sizeof(char *) * max);
    if (queue->items == NULL) {
        free(queue);
        return NULL;
    }

    return queue;
}

void destroy_queue(t_queue *queue) {
    if (queue == NULL) {
        return;
    }
    free(queue->items);
    free(queue);
}

int is_full(t_queue *queue) {
    if (queue == NULL) {
        return 1;
    }
    return queue->size >= queue->max;
}

int is_empty(t_queue *queue) {
    if (queue == NULL) {
        return 1;
    }
    return queue->size <= 0;
}

int in(t_queue *queue, char *elem) {
    if (queue == NULL || is_full(queue)) {
        return 0;
    }

    queue->items[queue->end_index] = elem;
    queue->end_index = (queue->end_index + 1) % queue->max;
    queue->size++;

    return 1;
}

int out(t_queue *queue, char **elem_return) {
    if (queue == NULL || elem_return == NULL || is_empty(queue)) {
        return 0;
    }

    *elem_return = queue->items[queue->begin_index];
    queue->begin_index = (queue->begin_index + 1) % queue->max;
    queue->size--;

    return 1;
}
