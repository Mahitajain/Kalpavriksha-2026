#ifndef INPUT_READER_H
#define INPUT_READER_H

#include <stdbool.h>

typedef struct {
    int totalElements;
    int producerCount;
    int consumerCount;
    int bufferCapacity;
} SystemConfiguration;

bool readSystemConfiguration(SystemConfiguration *configuration);
bool isValueWithinRange(int value, int minimumValue, int maximumValue);
bool isSystemConfigurationValid(const SystemConfiguration *configuration);
bool isElementValueValid(int value);
bool readInputElements(int *inputElements, int totalElements);

#endif
