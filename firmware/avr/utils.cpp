#include "utils.h"

unsigned long djb2(unsigned long init, const void *buf, size_t len) {
  const unsigned char *ptr{ static_cast<const unsigned char *>(buf) };
  unsigned long hash{ init };

  /* h(i) = h(i - 1) * 33 ^ str[i] */
  while (len--) {
    hash = ((hash << 5) + hash) ^ *ptr++;
  }

  return hash;
}
