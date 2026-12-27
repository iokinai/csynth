#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef enum {
  ADSR_INIT_ERROR_SUSTAIN_IS_NOT_NORMALIZED = -1,
  ADSR_INIT_ERROR_DECAY_IS_ZERO = -2,
  ADSR_INIT_ERROR_OK = 0,
} adsr_init_error_t;

typedef enum {
  ADSR_STATE_ATTACK,
  ADSR_STATE_DECAY,
  ADSR_STATE_SUSTAIN,
  ADSR_STATE_RELEASE,
  ADSR_STATE_IDLE,
} adsr_state_t;

typedef struct {
  adsr_state_t current_state;
  uint32_t sample;

  uint32_t a;
  uint32_t d;
  float s;
  uint32_t r;
  float delta_d;

  float current_envelope;
  float release_start_envelope;
} adsr_t;

static inline bool adsr_is_normalized(float v) {
  return v >= 0.0f && v <= 1.0f;
}

adsr_init_error_t adsr_init(adsr_t *adsr, uint32_t a, uint32_t d, float s,
                            uint32_t r);

void adsr_note_on(adsr_t *adsr);

float adsr_next(adsr_t *adsr);

void adsr_note_off(adsr_t *adsr);

bool adsr_is_off(adsr_t *adsr);
