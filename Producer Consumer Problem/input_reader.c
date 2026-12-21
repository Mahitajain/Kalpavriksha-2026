#include <stdio.h>
#include "input_reader.h"
#include "constants.h"

bool readSystemConfiguration(SystemConfiguration *configuration){
    int valuesRead = scanf("%d %d %d %d", &configuration->totalElements, &configuration->producerCount, &configuration->consumerCount, &configuration->bufferCapacity);
    return valuesRead == CONFIGURATION_VALUE_COUNT;
}

bool isValueWithinRange(int value, int minimumValue, int maximumValue){
    return value >= minimumValue && value <= maximumValue;
}

bool isSystemConfigurationValid(const SystemConfiguration *configuration){
    return isValueWithinRange(configuration->totalElements, MINIMUM_ELEMENT_COUNT, MAXIMUM_ELEMENT_COUNT)
        && isValueWithinRange(configuration->producerCount, MINIMUM_PRODUCER_COUNT, MAXIMUM_PRODUCER_COUNT)
        && isValueWithinRange(configuration->consumerCount, MINIMUM_CONSUMER_COUNT, MAXIMUM_CONSUMER_COUNT)
        && isValueWithinRange(configuration->bufferCapacity, MINIMUM_BUFFER_CAPACITY, MAXIMUM_BUFFER_CAPACITY);
}

bool isElementValueValid(int value){
    return value >= MINIMUM_ELEMENT_VALUE;
}

bool readInputElements(int *inputElements, int totalElements){
    for(int elementIndex = 0; elementIndex < totalElements; elementIndex++){
        if(scanf("%d", &inputElements[elementIndex]) != SINGLE_VALUE_READ){
            return false;
        }
        if(!isElementValueValid(inputElements[elementIndex])){
            return false;
        }
    }
    return true;
}
