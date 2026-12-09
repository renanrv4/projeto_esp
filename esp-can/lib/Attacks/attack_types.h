#ifndef ATTACK_TYPES_H
#define ATTACK_TYPES_H

#include <stdint.h> 

enum AttackTypes : uint8_t{
    ATTACK_NONE = 0,
    ATTACK_SEQUENCE_PERTURBATION = 1,
    ATTACK_TIMING_MANIPULATION = 2,
    ATTACK_LOW_AND_SLOW_DOS = 3,
};

struct ExperimentConfig {
    uint32_t experimentId;  // Unique identifier for the experiment
    uint32_t run;           // Run number for the experiment
    uint32_t randomSeed;    // Random seed for reproducibility

    AttackTypes attackType; // Type of attack to be performed
};

struct AttackEvent {
    uint8_t eventId;       // Unique identifier for the event
    uint32_t timestamp;    // Timestamp of the event in milliseconds
    uint8_t label;         // Label for the event (e.g., normal, perturbed)
};

#endif // ATTACK_TYPES_H