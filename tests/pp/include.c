/* #include "file" reads the file in place of the line. */
int before;
#include "include/a.h"
int after = A;          /* a macro defined in a.h */
#include "include/guarded.h"
#include "include/guarded.h"        /* the guard leaves it out the second time */
#if 1
#include "include/b.h"  /* inside an if-section of this file */
#endif
#if 0
#include "include/missing.h"        /* a skipped group isn't read */
#endif
int end;
