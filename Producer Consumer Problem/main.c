#include <stdio.h>
#include <stdlib.h>
#include "input_reader.h"
#include "bounded_buffer.h"
#include "thread_manager.h"
#include "report.h"

int main(void){
    SystemConfiguration configuration;

    if(!readSystemConfiguration(&configuration)){
        fprintf(stderr, "Invalid input: expected four integers N P C S.\n");
        return EXIT_FAILURE;
    }
    if(!isSystemConfigurationValid(&configuration)){
        fprintf(stderr, "Invalid input: N, P, C or S is outside the allowed limits.\n");
        return EXIT_FAILURE;
    }

    int *inputElements = malloc(configuration.totalElements * sizeof(int));
    if(inputElements == NULL){
        fprintf(stderr, "Memory allocation failed.\n");
        return EXIT_FAILURE;
    }
    if(!readInputElements(inputElements, configuration.totalElements)){
        fprintf(stderr, "Invalid input: expected %d positive integers.\n", configuration.totalElements);
        free(inputElements);
        return EXIT_FAILURE;
    }
    if(!initializeBuffer(configuration.bufferCapacity)){
        fprintf(stderr, "Memory allocation failed.\n");
        free(inputElements);
        return EXIT_FAILURE;
    }

    ConsumptionSummary consumptionSummary;
    bool isRunSuccessful = runProducerConsumerSystem(&configuration, inputElements, &consumptionSummary);

    destroyBuffer();
    free(inputElements);

    if(!isRunSuccessful){
        fprintf(stderr, "Failed to create all threads.\n");
        return EXIT_FAILURE;
    }
    printConsumptionSummary(&consumptionSummary);
    return EXIT_SUCCESS;
}
