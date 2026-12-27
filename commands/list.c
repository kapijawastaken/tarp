#include "list.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <dirent.h>

#define PKGDIR "/var/lib/pkgtools/packages"

int list() {
  struct dirent **entries;
  int n = scandir(PKGDIR, &entries, nullptr, alphasort);

  if (n < 0) {
    fputs("Failed to read " PKGDIR "\n", stderr);
    return 1;
  }

  for (int i = 0; i < n; i++) {
    if (strcmp(entries[i]->d_name, ".") != 0 &&
	strcmp(entries[i]->d_name, "..") != 0) {
      printf("%s\n", entries[i]->d_name);
    }
    free(entries[i]);
  }
  
  free(entries);
  return 0;
}
