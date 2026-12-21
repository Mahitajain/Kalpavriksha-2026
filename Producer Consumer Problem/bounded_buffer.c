#include <stdlib.h>
#include "bounded_buffer.h"

BoundedBuffer sharedBuffer;

bool initializeBuffer(int capacity){
    sharedBuffer.elements = malloc(capacity * sizeof(int));
    if(sharedBuffer.elements == NULL){
        return false;
    }
    sharedBuffer.capacity = capacity;
    sharedBuffer.front = 0;
    sharedBuffer.rear = 0;
    sharedBuffer.count = 0;
    pthread_mutex_init(&sharedBuffer.bufferLock, NULL);
    pthread_cond_init(&sharedBuffer.notFull, NULL);
    pthread_cond_init(&sharedBuffer.notEmpty, NULL);
    return true;
}

bool isBufferFull(void){
    return sharedBuffer.count == sharedBuffer.capacity;
}

bool isBufferEmpty(void){
    return sharedBuffer.count == 0;
}

void placeElementAtRear(int value){
    sharedBuffer.elements[sharedBuffer.rear] = value;
    sharedBuffer.rear = (sharedBuffer.rear + 1) % sharedBuffer.capacity;
    sharedBuffer.count++;
}

int takeElementFromFront(void){
    int value = sharedBuffer.elements[sharedBuffer.front];
    sharedBuffer.front = (sharedBuffer.front + 1) % sharedBuffer.capacity;
    sharedBuffer.count--;
    return value;
}

void insertIntoBuffer(int value){
    pthread_mutex_lock(&sharedBuffer.bufferLock);
    while(isBufferFull()){
        pthread_cond_wait(&sharedBuffer.notFull, &sharedBuffer.bufferLock);
    }
    placeElementAtRear(value);
    pthread_cond_signal(&sharedBuffer.notEmpty);
    pthread_mutex_unlock(&sharedBuffer.bufferLock);
}

int removeFromBuffer(void){
    pthread_mutex_lock(&sharedBuffer.bufferLock);
    while(isBufferEmpty()){
        pthread_cond_wait(&sharedBuffer.notEmpty, &sharedBuffer.bufferLock);
    }
    int value = takeElementFromFront();
    pthread_cond_signal(&sharedBuffer.notFull);
    pthread_mutex_unlock(&sharedBuffer.bufferLock);
    return value;
}

void destroyBuffer(void){
    pthread_mutex_destroy(&sharedBuffer.bufferLock);
    pthread_cond_destroy(&sharedBuffer.notFull);
    pthread_cond_destroy(&sharedBuffer.notEmpty);
    free(sharedBuffer.elements);
    sharedBuffer.elements = NULL;
}
