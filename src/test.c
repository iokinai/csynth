#include <esynth/oscillator.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
  const char *path = "./output.csv";
  const uint32_t SAMPLE_RATE = 48000;

  FILE *file = fopen(path, "w");
  if (!file) {
    fprintf(stderr, "Could not open file: %s\n", path);
    return EXIT_FAILURE;
  }

  soa_oscillators_t oscillators;

  const float frequencies[_MAX_VOICES] = {110.0f, 146.83f, 164.81f, 196.0f,
                                          220.0f, 261.63f, 293.66f, 329.63f,
                                          392.0f, 440.0f,  493.88f, 523.25f};

  for (int i = 0; i < _MAX_VOICES; ++i) {
    soa_oscillator_init(&oscillators, i, frequencies[i], SAMPLE_RATE);
  }

  float results[_MAX_VOICES];

  fprintf(file, "sample");

  for (int i = 0; i < _MAX_VOICES; ++i)
    fprintf(file, ",voice_%d", i);

  fprintf(file, "\n");

  const uint64_t total_samples = SAMPLE_RATE * 2;

  for (uint64_t sample = 0; sample < total_samples; ++sample) {
    soa_oscillators_next(&oscillators, results);

    fprintf(file, "%llu", (unsigned long long)sample);

    for (int i = 0; i < _MAX_VOICES; ++i)
      fprintf(file, ",%.9f", results[i]);

    fprintf(file, "\n");
  }

  fclose(file);

  return EXIT_SUCCESS;
}
