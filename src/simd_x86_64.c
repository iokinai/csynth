#include <esynth/simd.h>
#include <immintrin.h>
#include <stddef.h>

void simd_multiply_float(const float *a, const float *b, float *result,
                         size_t count) {
  size_t i = 0;

  if (__builtin_cpu_supports("avx")) {
    for (; i + 8 <= count; i += 8) {
      __m256 va = _mm256_loadu_ps(a + i);
      __m256 vb = _mm256_loadu_ps(b + i);

      __m256 vr = _mm256_mul_ps(va, vb);

      _mm256_storeu_ps(result + i, vr);
    }
  }

  for (; i < count; ++i)
    result[i] = a[i] * b[i];
}

void simd_multiply_float_single_value(const float *a, float b, float *result,
                                      size_t count) {
  size_t i = 0;

  if (__builtin_cpu_supports("avx")) {
    __m256 vb = _mm256_set1_ps(b);

    for (; i + 8 <= count; i += 8) {
      __m256 va = _mm256_loadu_ps(a + i);

      __m256 vr = _mm256_mul_ps(va, vb);

      _mm256_storeu_ps(result + i, vr);
    }
  }

  for (; i < count; ++i)
    result[i] = a[i] * b;
}
