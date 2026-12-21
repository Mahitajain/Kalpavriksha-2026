#ifndef REPORT_H
#define REPORT_H

#include "consumer.h"

typedef struct {
    long long totalConsumedCount;
    long long totalConsumedSum;
} ConsumptionSummary;

ConsumptionSummary combineConsumerResults(const ConsumerResult *consumerResults, int consumerCount);
void printConsumptionSummary(const ConsumptionSummary *consumptionSummary);

#endif
