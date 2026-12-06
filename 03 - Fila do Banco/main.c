#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

#define MAX_QUEUE 200
#define MAX_ATTENDED 400
#define MAX_NAME 50

void enqueue_client(t_queue *queue, char *client_name) {
    if (!in(queue, client_name)) {
        free(client_name);
    }
}

void call_next_client(t_queue *priority_queue, t_queue *general_queue, char **attended, int *attended_count, int *consecutive_priority) {
    char *client_name = NULL;

    if (!is_empty(priority_queue) && (*consecutive_priority < 3 || is_empty(general_queue))) {
        out(priority_queue, &client_name);
        (*consecutive_priority)++;
    } else if (!is_empty(general_queue)) {
        out(general_queue, &client_name);
        *consecutive_priority = 0;
    }

    if (client_name != NULL) {
        if (*attended_count < MAX_ATTENDED) {
            attended[(*attended_count)++] = client_name;
        } else {
            free(client_name);
        }
    }
}

void print_attended_clients(char **attended, int attended_count) {
    for (int i = 0; i < attended_count; i++) {
        printf("%s\n", attended[i]);
        free(attended[i]);
    }
}

void clear_remaining_clients(t_queue *queue) {
    char *client_name;

    while (!is_empty(queue)) {
        out(queue, &client_name);
        free(client_name);
    }
}

int main() {
    t_queue *general_queue = create_queue(MAX_QUEUE);
    t_queue *priority_queue = create_queue(MAX_QUEUE);

    if (general_queue == NULL || priority_queue == NULL) {
        destroy_queue(general_queue);
        destroy_queue(priority_queue);
        return 1;
    }

    char *attended[MAX_ATTENDED];
    int attended_count = 0;
    int consecutive_priority = 0;
    char command;

    while (scanf(" %c", &command) == 1) {
        if (command == 'g') {
            char *client_name = malloc(sizeof(char) * MAX_NAME);
            scanf("%49s", client_name);
            enqueue_client(general_queue, client_name);
        } else if (command == 'p') {
            char *client_name = malloc(sizeof(char) * MAX_NAME);
            scanf("%49s", client_name);
            enqueue_client(priority_queue, client_name);
        } else if (command == 's') {
            call_next_client(priority_queue, general_queue, attended, &attended_count, &consecutive_priority);
        } else if (command == 'f') {
            break;
        }
    }

    print_attended_clients(attended, attended_count);

    clear_remaining_clients(general_queue);
    clear_remaining_clients(priority_queue);

    destroy_queue(general_queue);
    destroy_queue(priority_queue);

    return 0;
}
