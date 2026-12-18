/* expect: '#endif' without '#if' */
/* the header can't close an if-section of the file that includes it, */
/* not even this one, which has no #endif of its own */
#if 1
#include "include/endif.h"
