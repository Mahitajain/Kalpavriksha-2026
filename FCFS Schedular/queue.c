#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

void queue_init(Queue *queue){
    queue->head = NULL;
    queue->tail = NULL;
    queue->size = 0;
}

bool queue_is_empty(const Queue *queue){
    return queue->size == 0;
}

void queue_push(Queue *queue, PCB *process){
    QueueNode *new_node = malloc(sizeof(QueueNode));

    if (new_node == NULL) {
        fprintf(stderr, "Memory Allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    new_node->process = process;
    new_node->next = NULL;

    if (queue->tail == NULL) {
        queue->head = new_node;
    }
    else {
        queue->tail->next = new_node;
    }
    queue->tail = new_node;
    queue->size++;
}

PCB *queue_pop(Queue *queue){
    if (queue->head == NULL) {
        return NULL;
    }

    QueueNode *front_node = queue->head;
    PCB *process = front_node->process;

    queue->head = front_node->next;
    if (queue->head == NULL) {
        queue->tail = NULL;
    }
    free(front_node);
    queue->size--;
    return process;
}

// Removes the process with the given PID from anywhere in the queue.
bool queue_remove(Queue *queue, int pid){
    QueueNode *previous = NULL;
    QueueNode *current = queue->head;

    while (current != NULL) {
        if (current->process->pid == pid) {
            if (previous == NULL) {
                queue->head = current->next;
            }
            else {
                previous->next = current->next;
            }
            if (current == queue->tail) {
                queue->tail = previous;
            }
            free(current);
            queue->size--;
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;
}
