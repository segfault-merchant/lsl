#include <errno.h>
#include <linux/limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/stat.h>

#include "../include/path.h"
#include "../include/util.h"

struct Path {
  char *buf;
  size_t len;
};

// Check if a paths length lies on the interval [1, PATH_MAX - 1]
//
// Returns the path length or -1 on error
static int is_length_valid(const char *s) {
  // Path cannot be empty on unix
  if (s[0] == '\0') {
    fprintf(stderr, "Path cannot be empty");

    errno = EINVAL;
    return -1;
  }

  int length = strlen(s);
  if (length >= PATH_MAX) {
    fprintf(stderr, "Path cannot be longer than %d", PATH_MAX);

    errno = ENAMETOOLONG;
    return -1;
  }

  return length;
}

// Resolve a path such that special characters are expanded
//
// Expanded characters are ~ and .
static char *resolve_path(char *s) {
  if (s[0] == '~') {
    const char *home_dir = home();
    // Increment s to remove ~, should then start with /
    return join(home_dir, (s + 1), NULL);
  }

  if (s[0] == '.') {
    const char *cwd = pwd();
    // Increment s to remove ., should then start with /
    return join(cwd, (s + 1), NULL);
  }

  return s; // No resolution required
}

// Remove the trailing slash from any string as convention
static void rm_trailing_slash(char *s) {
  size_t len = strlen(s);

  if (s[len - 1] != '/') {
    return;
  }

  s[len - 1] = '\0';
}

Path *InitPath(const char *s) {
  if (s == NULL) {
    fprintf(stderr, "Path cannot be null");

    errno = EINVAL;
    return NULL;
  }

  int path_len = is_length_valid(s);
  if (path_len == -1) {
    return NULL; // errno should be preserved
  }

  Path *p = malloc(sizeof(*p));
  if (p == NULL) {
    int err = errno;
    fprintf(stderr, "malloc failed, unrecoverable error");

    errno = err;
    return NULL;
  }

  char *buf = strdup(s);
  char *resolved_buf = resolve_path(buf);
  // fn only shrinks string so memory should be safe
  rm_trailing_slash(resolved_buf);

  p->buf = strdup(resolved_buf);
  free(buf);

  if (p->buf == NULL) {
    free(p); // Free should not alter errno
    return NULL;
  }
  p->len = path_len;

  return p;
}

void FreePath(Path *p) {
  if (p == NULL) {
    return;
  }

  free(p->buf);
  free(p);
}

const char *PathRaw(Path *p) {
  if (p == NULL) {
    errno = EINVAL;
    return NULL;
  }

  return p->buf;
}

int PathLength(Path *p) {
  if (p == NULL) {
    errno = EINVAL;
    return -1;
  }

  return p->len;
}

#include <sys/stat.h>

bool PathExists(Path *p) {
  struct stat sb;
  // If error, file does not exist
  return stat(p->buf, &sb) == 0 ? true : false;
}

bool PathIsDir(Path *p) {
  struct stat sb;

  int code = stat(p->buf, &sb); // populate struct
  if (code != 0) {
    return false; // doesn't exist
  }

  return S_ISDIR(sb.st_mode);
}
