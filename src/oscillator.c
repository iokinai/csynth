#include <esynth/oscillator.h>
#include <esynth/simd.h>
#include <math.h>
#include <stddef.h>
#include <string.h>

#define PI_2 6.28318530717958647692

void soa_oscillator_init(soa_oscillators_t *osc, int i, float frequency,
                         float sample_rate) {
  osc->sample_rate[i] = sample_rate;
  osc->phase[i] = 0;
  osc->delta_phase[i] = frequency / sample_rate;
  osc->frequency[i] = frequency;
}

void soa_oscillators_next(soa_oscillators_t *osc, float result[_MAX_VOICES]) {
  float pi_2_phase[_MAX_VOICES];

  simd_multiply_float_single_value(osc->phase, PI_2, pi_2_phase, _MAX_VOICES);

  for (size_t i = 0; i < _MAX_VOICES; ++i) {
    // TODO: maybe vectorize?
    result[i] = sinf(pi_2_phase[i]);

    osc->phase[i] += osc->delta_phase[i];

    if (osc->phase[i] >= 1.0f)
      osc->phase[i] -= 1.0f;
  }
}
