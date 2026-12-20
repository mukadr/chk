/* expect: expected "file" or <file> after '#include', found '"include/a.h"' */
/* A string in quotes must stand alone. */
#define TWO "include/a.h" 1
#include TWO
