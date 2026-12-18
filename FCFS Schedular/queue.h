#ifndef QUEUE_H
#define QUEUE_H

/* FIFO linked-list queue of PCB pointers (used for ready, waiting and terminated). */

#include <stdbool.h>
#include "fcfs_scheduler.h"

void queue_init(Queue *queue);
bool queue_is_empty(const Queue *queue);
void queue_push(Queue *queue, PCB *process);
PCB *queue_pop(Queue *queue);
bool queue_remove(Queue *queue, int pid);

#endif
