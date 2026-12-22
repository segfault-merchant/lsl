#include <errno.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include <stdio.h>

const char *home() {
  const char *home = getenv("HOME");

  if (home == NULL) {
    fprintf(stderr, "PANIC: $HOME is not set in env");
    exit(1);
  }
  return home;
}

const char *pwd() {
  const char *cwd = getenv("PWD");
  if (cwd == NULL) {
    fprintf(stderr, "PANIC: $HOME is not set in env");
    exit(1);
  }
  return cwd;
}

int ends_with(const char *str, const char *substr) {
  if (str == NULL || substr == NULL) {
    errno = EINVAL;
    return -1;
  }

  if (strlen(substr) > strlen(str)) {
    errno = EINVAL;
    return -1;
  }

  size_t idx = strlen(str) - strlen(substr);
  const char *end_str = str + idx;

  fprintf(stderr, "\n%s : %s\n", substr, end_str);
  // fprintf(stderr, "strcmp = %d\n", strcmp(end_str, substr));

  return strcmp(end_str, substr) == 0;
}

char *join(const char *string, ...) {
  va_list args;
  char *result = "";
  size_t result_len = 0;

  va_start(args, string);
  // Iterate over variadic string args
  for (const char *s = string; s != NULL; s = va_arg(args, char *)) {
    size_t size = result_len + strlen(s) + 1;
    char *buffer = malloc(size);

    strcpy(buffer, result);
    strcat(buffer, s);

    result = buffer;
    result_len = size;
  }
  va_end(args);
  return result;
}
