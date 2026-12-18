/* expect: '#include' nested more than 200 deep */
/* with no guard, a file that includes itself would never end */
#include "include_self.c"
