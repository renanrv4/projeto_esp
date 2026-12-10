#ifndef EXPERIMENT_MANAGER_H
#define EXPERIMENT_MANAGER_H

#include "attack_types.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

enum ExperimentState : uint8_t {
    EXPERIMENT_IDLE = 0,
    EXPERIMENT_CONFIGURED,
    EXPERIMENT_RUNNING,
    EXPERIMENT_STOPPING
};

using ExperimentExecuteFn = void (*)(
    const ExperimentConfig& experiment,
    TaskHandle_t taskHandle
);

bool initializeExperimentManager();

bool configureExperiment(
    const ExperimentConfig& experiment,
    ExperimentExecuteFn executeFunction
);

bool startExperiment();
bool stopExperiment();

ExperimentState getExperimentState();

// Função utilizada pelos módulos para aguardar e verificar
// uma solicitação de interrupção.
bool waitExperimentInterval(
    TaskHandle_t taskHandle,
    uint32_t intervalMs
);

#endif