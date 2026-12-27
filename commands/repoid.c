#include "repoid.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fnv1a.h"
#include "help.h"
#include "mirrors.h"


int repoid(char **input) {
  if (input[0] == nullptr) {
    help();
    return 1;
   }
  char *entered = strdup(input[0]);
  char **mlist = mirrors(TZ);
  if (mlist == nullptr) {
    fputs("No repos available!\n", stderr);
    free(entered);
    return 1;
  }
  for (int i = 0; mlist[i] != nullptr; i++) {
    mlist[i][strcspn(mlist[i], "\n")] = '\0';
    char tmp[9];
    snprintf(tmp, 9, "%08x", fnv1a(mlist[i]));
    if (strcmp(entered, tmp) == 0) {
      free(entered);
      puts(mlist[i]);
      return 0;
    }
  }
  free(entered);
  fputs("Entered RepoID doesn't match any repos!\n", stderr);
  return 1;
}
