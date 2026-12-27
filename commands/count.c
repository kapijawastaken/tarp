#include "count.h"

#include <stdio.h>
#include <stdlib.h>

#include <dirent.h>

int count() {
  struct dirent **entries;
  int n = scandir("/var/lib/pkgtools/packages", &entries, nullptr, nullptr);

  if (n < 0) {
    fputs("Failed to read /var/lib/pkgtools/packages!\n", stderr);
    return 1;
  }
  
  for (int i = 0; i < n; i++) { free(entries[i]); }
  free(entries);
  printf("%d\n", n - 2); // n - 2 because of . and ..
  return 0;
}
