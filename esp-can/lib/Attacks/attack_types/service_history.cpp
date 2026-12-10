#include "service_history.h"

static ServiceRecord records[SERVICE_HISTORY_SIZE];

static uint8_t nextIndex = 0;
static uint8_t recordCount = 0;

static SemaphoreHandle_t serviceHistoryMutex = nullptr;

// Inicializa o histórico
bool initializeServiceHistory() {
    serviceHistoryMutex = xSemaphoreCreateMutex();

    if (serviceHistoryMutex == nullptr) {
        return false;
    }

    nextIndex = 0;
    recordCount = 0;

    return true;
}

// Adiciona um registro ao histórico
bool addServiceToHistory(
    uint32_t canId,
    const uint8_t* data,
    uint8_t dlc
) {
    if (data == nullptr || dlc > 8) {
        return false;
    }

    if (serviceHistoryMutex == nullptr) {
        return false;
    }

    if (xSemaphoreTake(serviceHistoryMutex, portMAX_DELAY) != pdTRUE) {
        return false;
    }

    ServiceRecord& record = records[nextIndex];

    record.timestamp = millis();
    record.canId = canId;
    record.dlc = dlc;

    memcpy(record.data, data, dlc);

    nextIndex = (nextIndex + 1) % SERVICE_HISTORY_SIZE;

    if (recordCount < SERVICE_HISTORY_SIZE) {
        recordCount++;
    }

    xSemaphoreGive(serviceHistoryMutex);

    return true;
}

// Recupera um registro do histórico
bool getServiceFromHistory(
    uint8_t index,
    ServiceRecord& record
) {
    if (serviceHistoryMutex == nullptr) {
        return false;
    }

    if (xSemaphoreTake(serviceHistoryMutex, portMAX_DELAY) != pdTRUE) {
        return false;
    }

    if (index >= recordCount) {
        xSemaphoreGive(serviceHistoryMutex);
        return false;
    }

    // Índice lógico: 0 representa o registro mais antigo.
    uint8_t oldestIndex =
        (nextIndex + SERVICE_HISTORY_SIZE - recordCount)
        % SERVICE_HISTORY_SIZE;

    uint8_t physicalIndex =
        (oldestIndex + index) % SERVICE_HISTORY_SIZE;

    record = records[physicalIndex];

    xSemaphoreGive(serviceHistoryMutex);

    return true;
}

// Retorna a quantidade de registros armazenados
uint8_t getServiceHistoryCount() {
    if (serviceHistoryMutex == nullptr) {
        return 0;
    }

    if (xSemaphoreTake(serviceHistoryMutex, portMAX_DELAY) != pdTRUE) {
        return 0;
    }

    uint8_t count = recordCount;

    xSemaphoreGive(serviceHistoryMutex);

    return count;
}