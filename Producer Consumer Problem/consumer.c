#include <stddef.h>
#include "consumer.h"
#include "bounded_buffer.h"
#include "constants.h"

void resetConsumerResult(ConsumerResult *consumerResult){
    consumerResult->consumedCount = 0;
    consumerResult->consumedSum = 0;
}

void recordConsumedElement(ConsumerResult *consumerResult, int value){
    consumerResult->consumedCount++;
    consumerResult->consumedSum += value;
}

void *consume(void *argument){
    ConsumerResult *consumerResult = argument;
    resetConsumerResult(consumerResult);

    int value = removeFromBuffer();
    while(value != TERMINATION_SIGNAL){
        recordConsumedElement(consumerResult, value);
        value = removeFromBuffer();
    }
    return NULL;
}
