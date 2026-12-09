#include "sequence_perturbation.h"

static SequencePerturbationConfig spConfig;

static bool configured = false;

bool validateSequencePerturbationConfig(const SequencePerturbationConfig& config) {
    if (config.duration == 0) {
        return false;
    }

    if (config.interval == 0) {
        return false;
    }

    if (config.scenario > SP_TEMPORAL_DISRUPTION) {
        return false;
    }

    return true;
}

bool configureSequencePerturbation(const SequencePerturbationConfig& config) {
    if (!validateSequencePerturbationConfig(config)) {
        return false;
    }

    spConfig = config;
    configured = true;

    return true;
}

void executeSequencePerturbation(const ExperimentConfig& experiment, TaskHandle_t taskHandle) {
    if (!configured || taskHandle == nullptr) {
        return;
    }

    // A lógica específica será implementada posteriormente.
}