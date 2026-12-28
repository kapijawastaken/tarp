#include "tmpdir.h"

#include <stdio.h>

#include "fnv1a.h"

char *tmpdir(char *str) {
  static char output[19]; // "/tmp/tarp/" + 8 hex chars + null
  unsigned int h = fnv1a(str);
  snprintf(output, sizeof(output), "/tmp/tarp/%08x", h);
  return output;
}
