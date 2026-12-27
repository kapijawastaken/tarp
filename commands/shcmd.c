#include "shcmd.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "help.h"


int shcmd(enum Mode mode, int argc, char **argv) {

  char *cmd;

  if (argc <= 0) {
    help();
    return 1;
  }

  switch (mode) {
  case r:
    cmd = "removepkg";
    break;
  case i:
    cmd = "installpkg";
    break;
  default:
    fputs("You called shcmd() using an"
	  "unsupported command as input!\n", stderr);
    return 1;
  }

  for (int i = 0; i < argc; i++) {
    char *tmp;
    asprintf(&tmp, "%s %s", cmd, argv[i]);
    if (i > 0) { // because the first iteration points to a string literal
      free(cmd);
    }
    cmd = tmp;
  }
  
  FILE *fp = popen(cmd, "r");
  free(cmd);
  if (!fp) {
    fputs("Failed to open a shell!\n", stderr);
    return 1;
  }
  
  int c; // fgetc returns int, EOF is -1
  while ((c = fgetc(fp)) != EOF) {
    putchar(c);
  }
  pclose(fp);
  return 0;
}
