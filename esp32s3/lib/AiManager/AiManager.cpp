#include "AiManager.h"
#include "PzemManager.h"
#include "modeldata.h"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_error_reporter.h"
#include <TelnetStream.h>
#include <cstring>
#include "NtpManager.h"

static const tflite::Model* model = tflite::GetModel(model_tflite);
static tflite::MicroMutableOpResolver<7> resolver;

bool loadOps() {
    if (resolver.AddExpandDims() != kTfLiteOk) return false;
    if (resolver.AddConv2D() != kTfLiteOk) return false;
    if (resolver.AddReshape() != kTfLiteOk) return false;
    if (resolver.AddLeakyRelu() != kTfLiteOk) return false;
    if (resolver.AddReduceMax() != kTfLiteOk) return false;
    if (resolver.AddFullyConnected() != kTfLiteOk) return false;
    if (resolver.AddSoftmax() != kTfLiteOk) return false;
    return true;
};

constexpr int kArenaSize = 6 * 1024;
static uint8_t tensor_arena[kArenaSize];

static tflite::MicroErrorReporter error_reporter;
static tflite::MicroInterpreter* interpreter = nullptr;

// My 30x4 matrix
constexpr int BUFFER_SIZE = 30;
constexpr int NUM_FEATURES = 4;

static const float MEAN[4] = {124.9059f, 1.6194f, 184.6622f, 0.8572f};
static const float STD[4]  = {1.7388f, 1.2894f, 146.7853f, 0.1968f};

static float sample_buffer[BUFFER_SIZE][NUM_FEATURES];

static int buffer_count = 0;
static uint64_t last_processed_timestamp = 0;
static float last_prediction = 0.0f;
constexpr int THRESHOLD = 10;
static int current_state = 0;
static int on_votes = 0;
static int off_votes = 0;
static uint64_t last_change_ts = 0;

// [TEMP-ARENA] remove once the arena size is confirmed
static size_t arena_used = 0;

bool allocateMemoryAndEngine() {
    static tflite::MicroInterpreter static_interpreter(
        model, resolver, tensor_arena, kArenaSize, &error_reporter
    );
    interpreter = &static_interpreter;
    if (interpreter->AllocateTensors() != kTfLiteOk) {
        TelnetStream.println("[AI]: AllocateTensors FAILED (arena too small)");
        return false;
    }
    arena_used = interpreter->arena_used_bytes();   // [TEMP-ARENA]
    return true;
}

bool AiManager::begin() {
    if (!loadOps()) {
        return false;
    }
    if (!allocateMemoryAndEngine()) {
        return false;
    }
    buffer_count = 0;
    last_processed_timestamp = 0;
    return true;
}

bool AiManager::process() {
    uint64_t ts = PzemManager::getTimestamp();

    if (last_processed_timestamp > 0 && (ts - last_processed_timestamp > 1100)) {
        TelnetStream.println("[AI]: Time gap detected. Resetting buffer.");
        buffer_count = 0;
    }

    last_processed_timestamp = ts;

    float v  = PzemManager::getVoltage();
    float c  = PzemManager::getCurrent();
    float p  = PzemManager::getPower();
    float pf = PzemManager::getPf();

    if (buffer_count < BUFFER_SIZE) {
        sample_buffer[buffer_count][0] = v;
        sample_buffer[buffer_count][1] = c;
        sample_buffer[buffer_count][2] = p;
        sample_buffer[buffer_count][3] = pf;
        buffer_count++;
        return false;
    }
    else {
        memmove(&sample_buffer[0], &sample_buffer[1], 464);

        sample_buffer[BUFFER_SIZE - 1][0] = v;
        sample_buffer[BUFFER_SIZE - 1][1] = c;
        sample_buffer[BUFFER_SIZE - 1][2] = p;
        sample_buffer[BUFFER_SIZE - 1][3] = pf;
    }

    float start = 0.0f;
    float end   = 0.0f;
    for (int i = 0; i < 5; i++) {
        start += sample_buffer[i][2];
        end   += sample_buffer[BUFFER_SIZE - 5 + i][2];
    }
    start /= 5.0f;
    end   /= 5.0f;
    float delta = end - start;

    bool state_changed = false;
    bool delta_in_range = (-115.0f <= delta && delta <= -75.0f) ||
                          (75.0f <= delta && delta <= 150.0f);

    if (!delta_in_range) {
        on_votes = 0;
        off_votes = 0;
        return state_changed;
    }

    float *input = interpreter->input(0)->data.f;
    for (int i = 0; i < BUFFER_SIZE; i++) {
        for (int j = 0; j < NUM_FEATURES; j++) {
            input[i * NUM_FEATURES + j] =
                (sample_buffer[i][j] - MEAN[j]) / (STD[j] + 1e-8f);
        }
    }

    interpreter->Invoke();
    float *probs = interpreter->output(0)->data.f;
    float p_on  = probs[1];
    float p_off = probs[2];

    if (delta >= 75.0f && p_on >= 0.90f) {
        on_votes++;
        off_votes = 0;
    }
    else if (delta <= -75.0f && p_off >= 0.90f) {
        off_votes++;
        on_votes = 0;
    }
    else {
        on_votes = 0;
        off_votes = 0;
    }

    if (on_votes >= THRESHOLD) {
        current_state = 1;
        last_change_ts = NtpManager::getEpochMillis() - (THRESHOLD * 1000ULL);
        on_votes = 0;

        TelnetStream.printf("[EVENT]: Fridge turned ON at %llu ms\n", last_change_ts);
        state_changed = true;
    }
    else if (off_votes >= THRESHOLD) {
        current_state = 0;
        last_change_ts = NtpManager::getEpochMillis() - (THRESHOLD * 1000ULL);
        off_votes = 0;

        TelnetStream.printf("[EVENT]: Fridge turned OFF at %llu ms\n", last_change_ts);
        state_changed = true;
    }

    return state_changed;
}

float AiManager::getLastPrediction() {
    return last_prediction;
}

int AiManager::getBufferCount() {
    return buffer_count;
}

void AiManager::resetBuffer() {
    buffer_count = 0;
}

uint64_t AiManager::getLastChangeTimestamp() {
    return last_change_ts;
}

int AiManager::getCurrentState() {
    return current_state;
}

// [TEMP-ARENA] remove this function once the arena size is confirmed
size_t AiManager::getArenaUsed() {
    return arena_used;
}
