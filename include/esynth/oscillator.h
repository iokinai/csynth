#pragma once

#ifndef _MAX_VOICES
#define _MAX_VOICES 12
#endif

typedef struct {
  float sample_rate[_MAX_VOICES];
  float phase[_MAX_VOICES];
  float delta_phase[_MAX_VOICES];
  float frequency[_MAX_VOICES];
} soa_oscillators_t;

void soa_oscillator_init(soa_oscillators_t *osc, int i, float frequency,
                         float sample_rate);

void soa_oscillators_next(soa_oscillators_t *osc, float result[_MAX_VOICES]);
