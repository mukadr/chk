/* expect: can't open <next_missing.h> */
/* next_missing.h is only in tests/include, and #include_next in it doesn't look there again */
#include <next_missing.h>
