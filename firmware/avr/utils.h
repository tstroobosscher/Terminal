#pragma once

#include <stddef.h>

constexpr bool is_power_of_2(unsigned int v) {
  return v && ((v & (v - 1)) == 0);
}

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

#define trap(...)        \
  do {                   \
    printf(__VA_ARGS__); \
    while (true)         \
      ;                  \
  } while (0)

unsigned long djb2(unsigned long init, const void *buf, size_t len);

inline unsigned long djb2(const void *buf, size_t len) {
  return djb2(5831U, buf, len);
}
