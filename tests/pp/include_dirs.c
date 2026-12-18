/* a "file" that isn't next to this one is looked for in the -I directories */
#include "dir_only.h"               /* only in tests/include */
#include "include/both.h"           /* also in tests/include, but the one next to this file wins */
int end;
