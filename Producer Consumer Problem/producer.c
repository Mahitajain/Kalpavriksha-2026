#include <stddef.h>
#include "producer.h"
#include "bounded_buffer.h"

void assignProducerTasks(ProducerTask *producerTasks, int producerCount, const int *inputElements, int totalElements){
    int elementsPerProducer = totalElements / producerCount;
    int remainingElements = totalElements % producerCount;
    int nextStartIndex = 0;

    for(int producerIndex = 0; producerIndex < producerCount; producerIndex++){
        int extraElement = (producerIndex < remainingElements) ? 1 : 0;
        producerTasks[producerIndex].inputElements = inputElements;
        producerTasks[producerIndex].startIndex = nextStartIndex;
        producerTasks[producerIndex].elementCount = elementsPerProducer + extraElement;
        nextStartIndex += producerTasks[producerIndex].elementCount;
    }
}

void *produce(void *argument){
    const ProducerTask *producerTask = argument;
    int endIndex = producerTask->startIndex + producerTask->elementCount;

    for(int elementIndex = producerTask->startIndex; elementIndex < endIndex; elementIndex++){
        insertIntoBuffer(producerTask->inputElements[elementIndex]);
    }
    return NULL;
}
