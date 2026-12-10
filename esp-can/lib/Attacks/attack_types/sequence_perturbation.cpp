#include "sequence_perturbation.h"
#include "experiment_manager.h"
#include <Arduino.h>
#include "flash_state.h"
#include "uds_services.h"
#include <esp_system.h>
#include "attack_types/service_history.h"

static SequencePerturbationConfig spConfig;

static bool configured = false;

static uint32_t getRandomInterval() {
    uint32_t minInterval = spConfig.interval / 2;

    if (minInterval == 0) {
        minInterval = 1;
    }

    return random(minInterval, spConfig.interval + 1);
}

static bool waitForExperimentInterval(uint32_t intervalMs) {
    uint32_t startTime = millis();

    while ((uint32_t)(millis() - startTime) < intervalMs) {

        if (getExperimentState() != EXPERIMENT_RUNNING) {
            return false;
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }

    return getExperimentState() == EXPERIMENT_RUNNING;
}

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

    if (spConfig.reproducible) {
        randomSeed(experiment.randomSeed);
    } else {
        randomSeed(esp_random());
    }  

    Serial.printf(
        "[SEQUENCE PERTURBATION] Starting experiment %lu, run %lu\n",
        (unsigned long)experiment.experimentId,
        (unsigned long)experiment.run
    );

    uint32_t startTime = millis();

    while ((uint32_t)(millis() - startTime) < spConfig.duration) {

        if (getExperimentState() != EXPERIMENT_RUNNING) {
            break;
        }  

        // Selecionar o cenário
        FlashState currentFlashState = flashState;
        switch (spConfig.scenario) {
            case SP_SERVICE_INSERTION:
                if(currentFlashState == FS_TRANSFER_DATA) {
                    executeServiceInsertion();
                }
                break;
            case SP_SERVICE_REPETITION:
                break;

            case SP_SERVICE_VARIATION:
                break;

            case SP_TEMPORAL_DISRUPTION:
                if(currentFlashState == FS_TRANSFER_DATA) {
                    executeTemporalDisruption();
                }
                break;
        }

        // Calcular quanto tempo ainda resta
        uint32_t elapsed = millis() - startTime;
        if(elapsed >= spConfig.duration) {
            break;
        }
        uint32_t remaining = spConfig.duration - elapsed;
        uint32_t waitTime = getRandomInterval();

        if(waitTime > remaining) {
            waitTime = remaining;
        }

        if (!waitForExperimentInterval(waitTime)) {
            break;
        }
    }
    Serial.printf(
        "[SEQUENCE PERTURBATION] Finished experiment %lu, run %lu\n",
        (unsigned long)experiment.experimentId,
        (unsigned long)experiment.run
    );
}

enum InsertionEvent : uint8_t {
    INSERTION_EXTENDED_SESSION = 0,
    INSERTION_SECURITY_ACCESS,
    INSERTION_PROGRAMMING_SESSION,
    INSERTION_EVENT_COUNT
};

static void executeServiceInsertion() {
    InsertionEvent selectedEvent = static_cast<InsertionEvent>(random(0, INSERTION_EVENT_COUNT));
    switch (selectedEvent) {
        case INSERTION_EXTENDED_SESSION:
            sendExtendedDiagnosticSessionRequest(LABEL_SEQ_PERTURB);
            break;

        case INSERTION_SECURITY_ACCESS:
            sendSecurityRequestSeed(LABEL_SEQ_PERTURB);
            break;

        case INSERTION_PROGRAMMING_SESSION:
            sendProgrammingDiagnosticSessionRequest(LABEL_SEQ_PERTURB);
            break;
        default:
            break;
    }
}

static void executeServiceRepetition() {
    uint8_t count = getServiceHistoryCount();
    if (count == 0) {
        return;
    }
    for (uint8_t i = 0; i < count; i++) {
        ServiceRecord entry;
        if (!getServiceFromHistory(i, entry)) {
            continue;
        }
        sendMessage(entry.canId, entry.data, entry.dlc, "Repetition of historical service", LABEL_SEQ_PERTURB);
    }
}

// =============================================
// Repeats historical service messages with slight variations in their data payloads to simulate perturbations in the communication sequence.
// it is similar to payload variation attacks, but it is not attacking currently read messages it is attacking historical messages that were already read and stored in the service history.
// =============================================
static void executeServiceVariation() {
    uint8_t count = getServiceHistoryCount();
    if (count == 0) {
        return;
    }
    for (uint8_t i = 0; i < count; i++) {
        ServiceRecord entry;
        if (!getServiceFromHistory(i, entry)) {
            continue;
        }
        uint8_t variedData[8];
        memcpy(variedData, entry.data, entry.dlc);
        for (uint8_t j = 0; j < entry.dlc; j++) {
            variedData[j] ^= random(0, 256);
        }
        sendMessage(entry.canId, variedData, entry.dlc, "Variation of historical service", LABEL_SEQ_PERTURB);
    }
}

static void executeTemporalDisruption() {
    InsertionEvent selectedEvent = static_cast<InsertionEvent>(random(0, INSERTION_EVENT_COUNT));
    uint8_t qtd_before = random(1, 3); // Random number of messages before the disruption
    uint8_t qtd_after = random(1, 3); // Random number of messages after the disruption
    for(int i = 0; i < qtd_before; i++) {
        sendTesterPresent(LABEL_SEQ_PERTURB);
    }
    switch (selectedEvent) {
        case INSERTION_EXTENDED_SESSION:
            sendExtendedDiagnosticSessionRequest(LABEL_SEQ_PERTURB);
            break;
        case INSERTION_SECURITY_ACCESS:
            sendSecurityRequestSeed(LABEL_SEQ_PERTURB);   
            break;
        case INSERTION_PROGRAMMING_SESSION:
            sendProgrammingDiagnosticSessionRequest(LABEL_SEQ_PERTURB);
            break;
        default:
            sendTesterPresent(LABEL_SEQ_PERTURB);
            break;
    }
    for(int i = 0; i < qtd_after; i++) {
        sendTesterPresent(LABEL_SEQ_PERTURB);
    }
}