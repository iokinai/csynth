#include <esynth/adsr.h>

void adsr_note_on(adsr_t *adsr) {
  adsr->current_state = ADSR_STATE_ATTACK;
  adsr->sample = 0;
}

adsr_init_error_t adsr_init(adsr_t *adsr, uint32_t a, uint32_t d, float s,
                            uint32_t r) {
  if (!adsr_is_normalized(s)) {
    return ADSR_INIT_ERROR_SUSTAIN_IS_NOT_NORMALIZED;
  }

  if (d == 0) {
    return ADSR_INIT_ERROR_DECAY_IS_ZERO;
  }

  adsr->a = a;
  adsr->d = d;
  adsr->s = s;
  adsr->r = r;
  adsr->current_state = ADSR_STATE_IDLE;
  adsr->sample = 0;
  adsr->delta_d = (1.0f - adsr->s) / adsr->d;
  adsr->current_envelope = 0;
  adsr->release_start_envelope = 0;
  return ADSR_INIT_ERROR_OK;
}

float adsr_next(adsr_t *adsr) {
  switch (adsr->current_state) {
  case ADSR_STATE_ATTACK: {
    float result = 0.0f;

    if (adsr->a > 0.0f && adsr->sample < adsr->a) {
      result = (float)adsr->sample / adsr->a;
    }

    if (++adsr->sample >= adsr->a) {
      adsr->sample = 0.0f;
      adsr->current_state = ADSR_STATE_DECAY;
    }

    adsr->current_envelope = result;
    return result;
  }
  case ADSR_STATE_DECAY: {
    float result = 0.0f;

    if (adsr_is_normalized(adsr->s) && adsr->sample < adsr->d) {
      result = 1.0f - adsr->delta_d * adsr->sample;
    }

    if (++adsr->sample >= adsr->d) {
      adsr->sample = 0.0f;
      adsr->current_state = ADSR_STATE_SUSTAIN;
    }

    adsr->current_envelope = result;
    return result;
  }
  case ADSR_STATE_SUSTAIN: {
    if (!adsr_is_normalized(adsr->s)) {
      return 0.0f;
    }

    adsr->release_start_envelope = adsr->s;
    return adsr->s;
  }
  case ADSR_STATE_RELEASE: {
    float result = 0.0f;

    if (adsr->sample < adsr->r) {
      result =
          adsr->release_start_envelope * (1.0f - (float)adsr->sample / adsr->r);
    }

    if (++adsr->sample >= adsr->r) {
      adsr->current_state = ADSR_STATE_IDLE;
    }

    adsr->current_envelope = result;
    return result;
  }
  case ADSR_STATE_IDLE:
    return 0.0f;
  }
}

void adsr_note_off(adsr_t *adsr) {
  if (adsr->current_state == ADSR_STATE_RELEASE) {
    return;
  }

  adsr->sample = 0;
  adsr->release_start_envelope = adsr->current_envelope;
  adsr->current_state = ADSR_STATE_RELEASE;
}

bool adsr_is_off(adsr_t *adsr) {
  return adsr->current_state == ADSR_STATE_IDLE;
}
