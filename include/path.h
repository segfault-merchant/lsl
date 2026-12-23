#ifndef PATH_H
#define PATH_H

#include <linux/limits.h>
#include <stdbool.h>
#include <stddef.h>

#ifndef PATH_MAX
#define PATH_MAX 4096
#endif

typedef struct Path Path;

// Initialise a path from the raw string
//
// Path cannot be empty nor exceed max system size
//
// Returns NULL on error and sets errno
Path *InitPath(const char *s);
// Free an owned instance of Path
void FreePath(Path *p);
// Return the raw path as a pointer owned by the Path object
//
// Returns NULL and sets errno on error
const char *PathRaw(Path *p);
// Return the length of the path
//
// Return -1 and sets errno on error
int PathLength(Path *p);
// Return if the file exists
bool PathExists(Path *p);
// Return if the path is a directory
bool PathIsDir(Path *p);

#endif
