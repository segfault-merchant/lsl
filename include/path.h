#ifndef PATH_H
#define PATH_H

#include <stddef.h>

typedef struct Path Path;

// Initialise a path from the raw string
//
// Path cannot be empty nor exceed max system size
//
// Returns NULL on error and sets errno
Path *InitPath(const char *s);
// Free an owned instance of Path
void FreePath(Path *p);
// Return the raw path
const char *PathRaw(Path *p);
// Return the length of the path
//
// Return -1 and sets errno on error
int PathLength(Path *p);

#endif
