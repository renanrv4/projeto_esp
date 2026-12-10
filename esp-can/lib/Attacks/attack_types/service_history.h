#ifndef SERVICE_HISTORY_H
#define SERVICE_HISTORY_H

#include <Arduino.h>

#define SERVICE_HISTORY_SIZE 8

struct ServiceRecord {
    uint32_t timestamp;
    uint32_t canId;
    uint8_t dlc;
    uint8_t data[8];
};

bool initializeServiceHistory();

bool addServiceToHistory(
    uint32_t canId,
    const uint8_t* data,
    uint8_t dlc
);

bool getServiceFromHistory(
    uint8_t index,
    ServiceRecord& record
);

uint8_t getServiceHistoryCount();

#endif