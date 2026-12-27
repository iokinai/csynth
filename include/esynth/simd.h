#pragma once

#include <stddef.h>

void simd_multiply_float(const float *a, const float *b, float *result,
                         size_t count);

void simd_multiply_float_single_value(const float *a, float b, float *result,
                                      size_t count);
