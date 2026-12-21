#ifndef PRODUCER_H
#define PRODUCER_H

typedef struct {
    const int *inputElements;
    int startIndex;
    int elementCount;
} ProducerTask;

void assignProducerTasks(ProducerTask *producerTasks, int producerCount, const int *inputElements, int totalElements);
void *produce(void *argument);

#endif
