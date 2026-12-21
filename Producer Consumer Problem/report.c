#include <stdio.h>
#include "report.h"

ConsumptionSummary combineConsumerResults(const ConsumerResult *consumerResults, int consumerCount){
    ConsumptionSummary consumptionSummary = {0, 0};

    for(int consumerIndex = 0; consumerIndex < consumerCount; consumerIndex++){
        consumptionSummary.totalConsumedCount += consumerResults[consumerIndex].consumedCount;
        consumptionSummary.totalConsumedSum += consumerResults[consumerIndex].consumedSum;
    }
    return consumptionSummary;
}

void printConsumptionSummary(const ConsumptionSummary *consumptionSummary){
    printf("Total elements consumed: %lld\n", consumptionSummary->totalConsumedCount);
    printf("Sum of elements: %lld\n", consumptionSummary->totalConsumedSum);
}
