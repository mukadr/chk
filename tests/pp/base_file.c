/* options: -std=gnu11 */
/* GNU C's __BASE_FILE__ spells the name of the file the compiler was given, in a header it includes too, where __FILE__ is the header's: the kernel names its source so. It is a macro for #ifdef, as __FILE__ is. */
const char *base = __BASE_FILE__;
#include "include/base_file.h"
#ifdef __BASE_FILE__
int defined_too;
#endif
