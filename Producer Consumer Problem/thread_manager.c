#include "thread_manager.h"
#include "bounded_buffer.h"
#include "constants.h"

int startConsumerThreads(pthread_t *consumerThreads, ConsumerResult *consumerResults, int consumerCount){
    for(int consumerIndex = 0; consumerIndex < consumerCount; consumerIndex++){
        if(pthread_create(&consumerThreads[consumerIndex], NULL, consume, &consumerResults[consumerIndex]) != 0){
            return consumerIndex;
        }
    }
    return consumerCount;
}

int startProducerThreads(pthread_t *producerThreads, ProducerTask *producerTasks, int producerCount){
    for(int producerIndex = 0; producerIndex < producerCount; producerIndex++){
        if(pthread_create(&producerThreads[producerIndex], NULL, produce, &producerTasks[producerIndex]) != 0){
            return producerIndex;
        }
    }
    return producerCount;
}

void waitForThreads(pthread_t *threads, int threadCount){
    for(int threadIndex = 0; threadIndex < threadCount; threadIndex++){
        pthread_join(threads[threadIndex], NULL);
    }
}

void sendTerminationSignals(int consumerCount){
    for(int consumerIndex = 0; consumerIndex < consumerCount; consumerIndex++){
        insertIntoBuffer(TERMINATION_SIGNAL);
    }
}

bool runProducerConsumerSystem(const SystemConfiguration *configuration, const int *inputElements, ConsumptionSummary *consumptionSummary){
    pthread_t producerThreads[MAXIMUM_PRODUCER_COUNT];
    pthread_t consumerThreads[MAXIMUM_CONSUMER_COUNT];
    ProducerTask producerTasks[MAXIMUM_PRODUCER_COUNT];
    ConsumerResult consumerResults[MAXIMUM_CONSUMER_COUNT];
    int startedProducerCount = 0;

    assignProducerTasks(producerTasks, configuration->producerCount, inputElements, configuration->totalElements);
    int startedConsumerCount = startConsumerThreads(consumerThreads, consumerResults, configuration->consumerCount);
    if(startedConsumerCount == configuration->consumerCount){
        startedProducerCount = startProducerThreads(producerThreads, producerTasks, configuration->producerCount);
    }

    waitForThreads(producerThreads, startedProducerCount);
    sendTerminationSignals(startedConsumerCount);
    waitForThreads(consumerThreads, startedConsumerCount);

    *consumptionSummary = combineConsumerResults(consumerResults, startedConsumerCount);
    return startedConsumerCount == configuration->consumerCount && startedProducerCount == configuration->producerCount;
}
