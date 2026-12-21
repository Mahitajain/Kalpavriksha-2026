#ifndef THREAD_MANAGER_H
#define THREAD_MANAGER_H

#include <pthread.h>
#include <stdbool.h>
#include "producer.h"
#include "consumer.h"
#include "input_reader.h"
#include "report.h"

int startConsumerThreads(pthread_t *consumerThreads, ConsumerResult *consumerResults, int consumerCount);
int startProducerThreads(pthread_t *producerThreads, ProducerTask *producerTasks, int producerCount);
void waitForThreads(pthread_t *threads, int threadCount);
void sendTerminationSignals(int consumerCount);
bool runProducerConsumerSystem(const SystemConfiguration *configuration, const int *inputElements, ConsumptionSummary *consumptionSummary);

#endif
