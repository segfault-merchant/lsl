#ifndef UTIL_H
#define UTIL_H
// Return the home directory as set in env vars
//
// Panics on error
const char *home();
// Return the current working directory as set in env vars
//
// Panics on error
const char *pwd();
// Check if str ends with substr
//
// Returns -1 on error and sets errno
int ends_with(const char *str, const char *substr);
// Concatenate a variadic number of strings
//
// Final entry in the string list must be null to terminate iteration
//
// Returns NULL on error and sets errno
char *join(const char *s, ...);

#endif
