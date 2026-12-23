#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#include <dirent.h>

#include "../include/path.h"

int listdir(Path *path) {
  struct dirent *entry;
  DIR *dp;

  dp = opendir(PathRaw(path));

  if (dp == NULL) {
    perror("opendir");
    return -1;
  }

  while ((entry = readdir(dp)))
    puts(entry->d_name);

  closedir(dp);
  return 0;
}

int main(int argc, char **argv) {
  // int option_start = 2;
  // No args given argc == 1 => list cwd else use given path
  const char *string_path = argc <= 1 ? "." : argv[1];
  Path *p = InitPath(string_path);

  if (p == NULL) {
    int err = errno;
    fprintf(stderr, "Error initialising path; errno = %d", err);
    exit(1);
  }

  if (!PathIsDir(p)) {
    fprintf(stderr, "Cannot list something that isn't a directory");
    exit(1);
  }

  listdir(p);
  FreePath(p);

  return 0;
}
