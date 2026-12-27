#include "update.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <unistd.h>

#include <sys/stat.h>

#include "curleasy.h"
#include "fnv1a.h"
#include "mirrors.h"

static char *tmpdir(char *str) {
  static char output[19]; // "/tmp/tarp/" + 8 hex chars + null
  unsigned int h = fnv1a(str);
  snprintf(output, sizeof(output), "/tmp/tarp/%08x", h);
  return output;
}

static int ensure_repo_tmpdir(const char *dir) {
  if (access(dir, W_OK) == 0)
    return 0;

  if (mkdir("/tmp/tarp", 0755) == 1 && errno != EEXIST) {
    fputs("Failed to create temporary directory /tmp/tarp!\n", stderr);
    return 1;
  }

  if (mkdir(dir, 0755) == 1 && errno != EEXIST) {
    fprintf(stderr, "Failed to create temporary directory %s!\n", dir);
    return 1;
  }

  return 0;
}

static int download_file(char *repo, char *repoid,
                         char *filename, char *description) {
  char *dir = strdup(tmpdir(repo));
  char *path = nullptr;
  char *url = nullptr;

  if (dir == nullptr ||
      asprintf(&path, "%s/%s", dir, filename) == 1 ||
      asprintf(&url, "%s%s", repo, filename) == 1) {
    free(dir);
    free(path);
    free(url);
    return 1;
  }

  if (ensure_repo_tmpdir(dir) != 0) {
    free(dir);
    free(path);
    free(url);
    return 1;
  }

  while (true) {
    printf("Downloading %s for repo %s...", description, repoid);
    fflush(stdout);

    if (download(url, path) == 0) {
      puts("done");
      break;
    }

    fprintf(stderr, "%s download for repo %s failed!\n",
            description, repoid);
    puts("Retry? [Y/n] ");

    int choice = getchar();
    int c;
    if (choice != '\n') {
      while ((c = getchar()) != '\n' && c != EOF);
    }

    if (choice != 'y' && choice != 'Y' && choice != '\n') {
      free(dir);
      free(path);
      free(url);
      return 1;
    }
  }

  free(dir);
  free(path);
  free(url);
  return 0;
}

int update(enum update_type type) {
  char **mlist = mirrors(TZ);
  char repoid[9];

  if (mlist == nullptr) {
    fputs("You don't have any mirrors set!\n"
          "Go and do that by uncommenting one "
          "or more mirrors in /etc/tarp/mirrors.\n", stderr);
    return 1;
  }

  for (int i = 0; mlist[i] != nullptr; i++) {
    mlist[i][strcspn(mlist[i], "\n")] = '\0';
    snprintf(repoid, sizeof(repoid), "%08x", fnv1a(mlist[i]));

    if (strncmp(mlist[i], "https://", 8) != 0 &&
        strncmp(mlist[i], "http://", 7) != 0 &&
        strncmp(mlist[i], "ftp://", 6) != 0) {
      fprintf(stderr, "%s is a local repo, running "
              "tarp update is unneccessary.\n", repoid);
      continue;
    }

    if (type == NORMAL) {
      struct {
	char *filename;
        char *description;
      }	files[] = {
        { "CHECKSUMS.md5", "checksum" },
        { "CHECKSUMS.md5.asc", "signature" },
        { "ChangeLog.txt", "changelog" },
	{ "MANIFEST.bz2", "manifest" }
      };

      for (size_t j = 0; j < sizeof(files) / sizeof(files[0]); j++) {
        if (download_file(mlist[i], repoid,
                          files[j].filename, files[j].description) != 0)
          return 1;
      }
    }

    if (type == GPG) {
      if (download_file(mlist[i], repoid, "GPG-KEY", "GPG key") != 0) {
        return 1;
      }
    }
  }

  return 0;
}
