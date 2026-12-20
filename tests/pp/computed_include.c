/* An #include whose line is no file name as written is macro-expanded first (C99 6.10.2p4), as the kernel's #include TRACE_INCLUDE(TRACE_INCLUDE_FILE) is. */
#define QUOTED "include/a.h"
#include QUOTED
#define ANGLE <angle.h>
#include ANGLE                      /* the tokens from < to > name the file */
#define STR(x) #x
#define FILE(name) STR(include/name.h)
#include FILE(guarded)              /* a string a macro makes */
#define DIR include
#define HEADER(dir, name) <dir/name.h>
#include HEADER(DIR,both)           /* <include/both.h>, from its parts */
