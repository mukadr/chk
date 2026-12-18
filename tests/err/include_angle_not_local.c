/* expect: can't open <include/empty.h> */
/* include/empty.h is next to this file, but <file> isn't looked for there */
#include <include/empty.h>
