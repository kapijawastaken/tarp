#include "filesearch.h"

#include <bzlib.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "help.h"
#include "mirrors.h"
#include "tmpdir.h"

#define CHUNK_SIZE 65536 // 64 KiB

int filesearch(char **filesearch_arg) {
  if (filesearch_arg[0] == nullptr) {
    help();
    return 1;
  }
  char *entered = strdup(filesearch_arg[0]);
  char **mlist = mirrors(TZ);
  int bzerror;
  char buf[CHUNK_SIZE];
  char line[CHUNK_SIZE];
  size_t line_len = 0;

  for (int i = 0; mlist[i] != nullptr; i++) {
    mlist[i][strcspn(mlist[i], "\n")] = '\0';
    char *dir = strdup(tmpdir(mlist[i]));
    char *path = nullptr;
    asprintf(&path, "%s/MANIFEST.bz2", dir);
    FILE *fp = fopen(path, "r");
    if (!fp) {
      fputs("MANIFEST.bz2 not found!", stderr);
      return 1;
    }

    char *package = nullptr;
    int reported = 0;
    BZFILE *bp = BZ2_bzReadOpen(&bzerror, fp, 0, 0, nullptr, 0);

    while (bzerror == BZ_OK) {
      int n = BZ2_bzRead(&bzerror, bp, buf, CHUNK_SIZE);
      if (bzerror != BZ_OK && bzerror != BZ_STREAM_END) {
        break;
      }
      
      for (int j = 0; j < n; j++) {
        if (buf[j] == '\n') {
          line[line_len] = '\0';
          if (strncmp(line, "||   Package:", 13) == 0) {
            const char *pkg = strstr(line, "./");
            free(package);
            package = pkg ? strdup(pkg + 2) : nullptr;
            reported = 0;
          } else if (line[0] != '|' && line[0] != '+' && !reported &&
                     package && strstr(line, entered) != nullptr) {
            puts(package);
            reported = 1;
          }
          line_len = 0;
        } else if (line_len < sizeof(line) - 1) {
          line[line_len++] = buf[j];
        }
      }
    }

    if (line_len > 0) {
      line[line_len] = '\0';
      if (strncmp(line, "||   Package:", 13) == 0) {
        const char *pkg = strstr(line, "./");
        free(package);
        package = pkg ? strdup(pkg + 2) : nullptr;
        reported = 0;
      } else if (line[0] != '|' && line[0] != '+' && !reported &&
                 package && strstr(line, entered) != nullptr) {
        puts(package);
        reported = 1;
      }
    }

    free(package);
    BZ2_bzReadClose(&bzerror, bp);
    fclose(fp);
    free(path);
    free(dir);
  }

  return 0;
}
