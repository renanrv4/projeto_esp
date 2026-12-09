#include "experiment_manager.h"

#include <Arduino.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

static TaskHandle_t experimentTaskHandle = nullptr;
static SemaphoreHandle_t experimentMutex = nullptr;

static ExperimentConfig currentExperiment;
static ExperimentExecuteFn currentExecuteFunction = nullptr;

static ExperimentState experimentState = EXPERIMENT_IDLE;

static constexpr uint32_t NOTIFY_START = (1UL << 0);
static constexpr uint32_t NOTIFY_STOP  = (1UL << 1);


// =====================================================
// Experiment Task
// =====================================================

static void experimentTask(void* parameter) {

    for (;;) {

        uint32_t notification = 0;

        // Aguarda uma solicitação de início.
        xTaskNotifyWait(
            0,
            UINT32_MAX,
            &notification,
            portMAX_DELAY
        );

        if (!(notification & NOTIFY_START)) {
            continue;
        }

        ExperimentExecuteFn executeFunction = nullptr;

        xSemaphoreTake(experimentMutex, portMAX_DELAY);

        // Uma solicitação de stop pode chegar antes
        // de a task começar a executar o módulo.
        if (experimentState == EXPERIMENT_RUNNING) {
            executeFunction = currentExecuteFunction;
        }

        xSemaphoreGive(experimentMutex);

        if (executeFunction != nullptr) {
            executeFunction(currentExperiment, experimentTaskHandle);
        }

        xSemaphoreTake(experimentMutex, portMAX_DELAY);

        if (experimentState == EXPERIMENT_RUNNING ||
            experimentState == EXPERIMENT_STOPPING) {

            experimentState = EXPERIMENT_CONFIGURED;
        }

        xSemaphoreGive(experimentMutex);
    }
}


// =====================================================
// Initialization
// =====================================================

bool initializeExperimentManager() {

    if (experimentMutex != nullptr) {
        return false;
    }

    experimentMutex = xSemaphoreCreateMutex();

    if (experimentMutex == nullptr) {
        return false;
    }

    BaseType_t result = xTaskCreatePinnedToCore(
        experimentTask,
        "Experiment Task",
        4096,
        nullptr,
        2,
        &experimentTaskHandle,
        1
    );

    if (result != pdPASS) {
        vSemaphoreDelete(experimentMutex);
        experimentMutex = nullptr;
        return false;
    }

    return true;
}


// =====================================================
// Configuration
// =====================================================

bool configureExperiment(
    const ExperimentConfig& experiment,
    ExperimentExecuteFn executeFunction
) {

    if (experimentMutex == nullptr ||
        executeFunction == nullptr) {
        return false;
    }

    if (experiment.attackType == ATTACK_NONE) {
        return false;
    }

    xSemaphoreTake(experimentMutex, portMAX_DELAY);

    if (experimentState == EXPERIMENT_RUNNING ||
        experimentState == EXPERIMENT_STOPPING) {

        xSemaphoreGive(experimentMutex);
        return false;
    }

    currentExperiment = experiment;
    currentExecuteFunction = executeFunction;

    experimentState = EXPERIMENT_CONFIGURED;

    xSemaphoreGive(experimentMutex);

    return true;
}


// =====================================================
// Start
// =====================================================

bool startExperiment() {

    if (experimentMutex == nullptr ||
        experimentTaskHandle == nullptr) {
        return false;
    }

    xSemaphoreTake(experimentMutex, portMAX_DELAY);

    if (experimentState != EXPERIMENT_CONFIGURED ||
        currentExecuteFunction == nullptr) {

        xSemaphoreGive(experimentMutex);
        return false;
    }

    experimentState = EXPERIMENT_RUNNING;

    xSemaphoreGive(experimentMutex);

    BaseType_t result = xTaskNotify(
        experimentTaskHandle,
        NOTIFY_START,
        eSetBits
    );

    if (result != pdPASS) {

        xSemaphoreTake(experimentMutex, portMAX_DELAY);

        experimentState = EXPERIMENT_CONFIGURED;

        xSemaphoreGive(experimentMutex);

        return false;
    }

    return true;
}


// =====================================================
// Stop
// =====================================================

bool stopExperiment() {

    if (experimentMutex == nullptr ||
        experimentTaskHandle == nullptr) {
        return false;
    }

    xSemaphoreTake(experimentMutex, portMAX_DELAY);

    if (experimentState != EXPERIMENT_RUNNING) {
        xSemaphoreGive(experimentMutex);
        return false;
    }

    experimentState = EXPERIMENT_STOPPING;

    xSemaphoreGive(experimentMutex);

    xTaskNotify(
        experimentTaskHandle,
        NOTIFY_STOP,
        eSetBits
    );

    return true;
}


// =====================================================
// State
// =====================================================

ExperimentState getExperimentState() {

    if (experimentMutex == nullptr) {
        return EXPERIMENT_IDLE;
    }

    xSemaphoreTake(experimentMutex, portMAX_DELAY);

    ExperimentState state = experimentState;

    xSemaphoreGive(experimentMutex);

    return state;
}


// =====================================================
// Cooperative wait
// =====================================================

bool waitExperimentInterval(
    TaskHandle_t taskHandle,
    uint32_t intervalMs
) {
    if (taskHandle == nullptr) {
        return false;
    }

    const TickType_t start = xTaskGetTickCount();
    const TickType_t duration = pdMS_TO_TICKS(intervalMs);

    while ((xTaskGetTickCount() - start) < duration) {

        if (getExperimentState() != EXPERIMENT_RUNNING) {
            return false;
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }

    return getExperimentState() == EXPERIMENT_RUNNING;
}