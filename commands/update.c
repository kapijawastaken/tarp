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
  static char output[19]; // "/tmp/tarp/" (10) + 8 hex chars + null = 19
  unsigned int h = fnv1a(str);
  snprintf(output, sizeof(output), "/tmp/tarp/%08x", h);
  return output;
}

int update(enum update_type type) {
  char **mlist = mirrors(TZ);
  char *checksum_path = nullptr;
  char *signature_path = nullptr;
  char *changelog_path = nullptr;
  char *gpg_key_path = nullptr;
  char repoid[9];
  if (mlist == nullptr) {
    fputs("You don't have any mirrors set!\n"
	  "Go and do that by uncommenting one "
	  "or more mirrors in /etc/tarp/mirrors.\n", stderr);
    return 1;
  }
  for (int i = 0; mlist[i] != nullptr; i++) {
    mlist[i][strcspn(mlist[i], "\n")] = '\0';
    snprintf(repoid, 9, "%08x", fnv1a(mlist[i]));
    
    if (strncmp(mlist[i], "https://", 8) != 0 &&
        strncmp(mlist[i], "http://", 7) != 0 &&
	strncmp(mlist[i], "ftp://", 6) != 0) {
      fprintf(stderr, "%s is a local repo, running "
	      "tarp update is unneccessary.\n", repoid);
      continue;
    }
    if (type == NORMAL) {
      asprintf(&checksum_path, "%s/CHECKSUMS.md5", tmpdir(mlist[i]));
      if (access(tmpdir(mlist[i]), W_OK) == -1) {
	if (mkdir("/tmp/tarp", 0755) == -1 && errno != EEXIST) { // rwx,rx,rx
	  fputs("Failed to create temporary directory /tmp/tarp!\n", stderr);
	  return 1;
	}
	if (mkdir(tmpdir(mlist[i]), 0755) == -1 && errno != EEXIST) { // rwx,rx,rx
	  fprintf(stderr, "Failed to create temporary directory %s!\n",
		  tmpdir(mlist[i]));
	  return 1;
	}
      }
    
      char *checksum_url = nullptr;
      asprintf(&checksum_url, "%sCHECKSUMS.md5", mlist[i]);

    checksum:
      printf("Downloading checksum for repo %s...", repoid);
      fflush(stdout);  // prints it immediately, needed because no \n
      if (download(checksum_url, checksum_path) == 1) {
	fprintf(stderr, "Checksum download for repo %s failed!\n", repoid);
	printf("Retry? [Y/n] ");
	int choice = getchar();
	int c;
	if (choice != '\n') {
	  while ((c = getchar()) != '\n' && c != EOF);
	  // only discard if there's more on the line
	}
	if (choice == 'y' || choice == 'Y' || choice == '\n') { goto checksum; }
      }
      else {
	printf("done\n");
      }
      free(checksum_url);
      free(checksum_path);

      asprintf(&signature_path, "%s/CHECKSUMS.md5.asc", tmpdir(mlist[i]));
      if (access(tmpdir(mlist[i]), W_OK) == -1) {
	if (mkdir("/tmp/tarp", 0755) == -1 && errno != EEXIST) { // rwx,rx,rx
	  fputs("Failed to create temporary directory /tmp/tarp!\n", stderr);
	  return 1;
	}
	if (mkdir(tmpdir(mlist[i]), 0755) == -1 && errno != EEXIST) { // rwx,rx,rx
	  fprintf(stderr, "Failed to create temporary directory %s!\n",
		  tmpdir(mlist[i]));
	  return 1;
	}
      }

      char *signature_url = nullptr;
      asprintf(&signature_url, "%sCHECKSUMS.md5.asc", mlist[i]);

    signature:
      printf("Downloading signature for repo %s...", repoid);
      fflush(stdout);  // prints it immediately, needed because no \n
      if (download(signature_url, signature_path) == 1) {
	fprintf(stderr, "Signature download for repo %s failed!\n", repoid);
	printf("Retry? [Y/n] ");
	int choice = getchar();
	int c;
	if (choice != '\n') {
	  while ((c = getchar()) != '\n' && c != EOF);
	  // only discard if there's more on the line
	}
	if (choice == 'y' || choice == 'Y' || choice == '\n') { goto signature; }
      }
      else {
	printf("done\n");
      }
      free(signature_url);
      free(signature_path);
      
      asprintf(&changelog_path, "%s/ChangeLog.txt", tmpdir(mlist[i]));
      if (access(tmpdir(mlist[i]), W_OK) == -1) {
	if (mkdir("/tmp/tarp", 0755) == -1 && errno != EEXIST) { // rwx,rx,rx
	  fputs("Failed to create temporary directory /tmp/tarp!\n", stderr);
	  return 1;
	}
	if (mkdir(tmpdir(mlist[i]), 0755) == -1 && errno != EEXIST) { // rwx,rx,rx
	  fprintf(stderr, "Failed to create temporary directory %s!\n",
		  tmpdir(mlist[i]));
	  return 1;
	}
      }

      char *changelog_url = nullptr;
      asprintf(&changelog_url, "%sChangeLog.txt", mlist[i]);

    changelog:
      printf("Downloading changelog for repo %s...", repoid);
      fflush(stdout);  // prints it immediately, needed because no \n
      if (download(changelog_url, changelog_path) == 1) {
	fprintf(stderr, "Changelog download for repo %s failed!\n", repoid);
	printf("Retry? [Y/n] ");
	int choice = getchar();
	int c;
	if (choice != '\n') {
	  while ((c = getchar()) != '\n' && c != EOF);
	  // only discard if there's more on the line
	}
	if (choice == 'y' || choice == 'Y' || choice == '\n') { goto changelog; }
      }
      else {
	printf("done\n");
      }
      free(changelog_url);
      free(changelog_path);
    }
      
    if (type == GPG) {
      asprintf(&gpg_key_path, "%s/GPG-KEY", tmpdir(mlist[i]));
      if (access(tmpdir(mlist[i]), W_OK) == -1) {
	if (mkdir("/tmp/tarp", 0755) == -1 && errno != EEXIST) { // rwx,rx,rx
	  fputs("Failed to create temporary directory /tmp/tarp!\n", stderr);
	  return 1;
	}
	if (mkdir(tmpdir(mlist[i]), 0755) == -1 && errno != EEXIST) { // rwx,rx,rx
	  fprintf(stderr, "Failed to create temporary directory %s!\n",
		  tmpdir(mlist[i]));
	  return 1;
	}
      }

      char *gpg_key_url = nullptr;
      asprintf(&gpg_key_url, "%sGPG-KEY", mlist[i]);
      
    gpg_key:
      printf("Downloading GPG key for repo %s...", repoid);
    fflush(stdout);  // prints it immediately, needed because no \n
      if (download(gpg_key_url, gpg_key_path) == 1) {
	fprintf(stderr, "GPG key download for repo %s failed!\n", repoid);
	printf("Retry? [Y/n] ");
	int choice = getchar();
	int c;
	if (choice != '\n') {
	  while ((c = getchar()) != '\n' && c != EOF);
	  // only discard if there's more on the line
	}
	if (choice == 'y' || choice == 'Y' || choice == '\n') { goto gpg_key; }
      }
      else {
	printf("done\n");
      }
      free(gpg_key_url);
      free(gpg_key_path);
    }
  }
  return 0;
}
