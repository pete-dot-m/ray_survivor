#pragma once

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define CHECK(condition)                                                       \
  do {                                                                         \
    if (!(condition)) {                                                        \
      fprintf(stderr, "%s:%d: FAILED: %s\n", __FILE__, __LINE__, #condition);  \
      return EXIT_FAILURE;                                                     \
    }                                                                          \
  } while (0)

#define CHECK_FLOAT(actual, expected)                                          \
  CHECK(fabsf((actual) - (expected)) < 0.0001f)
