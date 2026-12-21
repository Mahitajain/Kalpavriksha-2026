#ifndef CONSUMER_H
#define CONSUMER_H

typedef struct {
    long long consumedCount;
    long long consumedSum;
} ConsumerResult;

void resetConsumerResult(ConsumerResult *consumerResult);
void recordConsumedElement(ConsumerResult *consumerResult, int value);
void *consume(void *argument);

#endif
