
#ifndef SEQUENCE_PERTURBATION_H
#define SEQUENCE_PERTURBATION_H

#include <stdint.h>
#include <stdbool.h>

enum SequencePerturbationScenario : uint8_t {
    SP_SERVICE_INSERTION = 0,
    SP_SERVICE_REPETITION = 1,
    SP_SERVICE_VARIATION = 2,
    SP_TEMPORAL_DISRUPTION = 3,
};

struct SequencePerturbationConfig {
    SequencePerturbationScenario scenario;

    uint32_t duration; // Duration of the perturbation in milliseconds
    uint32_t interval; // Interval between perturbations in milliseconds

    bool reproducible; // If true, the perturbation will be reproducible across runs; if false, it will be random
};

bool configureSequencePerturbation(
    const SequencePerturbationConfig& config
);

void startSequencePerturbation();
void stopSequencePerturbation();

#endif
