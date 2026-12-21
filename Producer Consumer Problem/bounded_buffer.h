#ifndef BOUNDED_BUFFER_H
#define BOUNDED_BUFFER_H

#include <pthread.h>
#include <stdbool.h>

typedef struct {
    int *elements;
    int capacity;
    int front;
    int rear;
    int count;
    pthread_mutex_t bufferLock;
    pthread_cond_t notFull;
    pthread_cond_t notEmpty;
} BoundedBuffer;

extern BoundedBuffer sharedBuffer;

bool initializeBuffer(int capacity);
bool isBufferFull(void);
bool isBufferEmpty(void);
void placeElementAtRear(int value);
int takeElementFromFront(void);
void insertIntoBuffer(int value);
int removeFromBuffer(void);
void destroyBuffer(void);

#endif
