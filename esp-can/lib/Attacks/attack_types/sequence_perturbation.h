#ifndef SEQUENCE_PERTURBATION_H
#define SEQUENCE_PERTURBATION_H

#include <stdint.h>
#include <stdbool.h>
#include <Arduino.h>
#include "attack_types.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

enum SequencePerturbationScenario : uint8_t {
    SP_SERVICE_INSERTION = 0,
    SP_SERVICE_REPETITION = 1,
    SP_SERVICE_VARIATION = 2,
    SP_TEMPORAL_DISRUPTION = 3,
};

struct SequencePerturbationConfig {
    SequencePerturbationScenario scenario;
    uint32_t duration;
    uint32_t interval;
    bool reproducible;
};

bool validateSequencePerturbationConfig(
    const SequencePerturbationConfig& config
);

bool configureSequencePerturbation(
    const SequencePerturbationConfig& config
);

void executeSequencePerturbation(
    const ExperimentConfig& experiment,
    TaskHandle_t taskHandle
);

static void executeServiceInsertion();
static void executeServiceRepetition();
static void executeServiceVariation();
static void executeTemporalDisruption();

#endif