
#include "sequence_perturbation.h"

static SequencePerturbationConfig spConfig;

static bool configured = false;
static bool running = false;

bool configureSequencePerturbation(
    const SequencePerturbationConfig& config
) {
    if (running) {
        return false;
    }

    if (config.duration == 0) {
        return false;
    }

    if (config.scenario > SP_TEMPORAL_DISRUPTION) {
        return false;
    }

    spConfig = config;
    configured = true;

    return true;
}

void startSequencePerturbation() {
    if (!configured || running) {
        return;
    }

    running = true;

    // A integração com a tarefa de execução será feita posteriormente.
}

void stopSequencePerturbation() {
    if (!running) {
        return;
    }

    running = false;

    // A integração com a tarefa de execução será feita posteriormente.
}
