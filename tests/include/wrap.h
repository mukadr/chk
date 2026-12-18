/* stands in front of next/wrap.h, as GCC's <limits.h> does before the C library's */
int before_wrapped;
#include_next <wrap.h>
int after_wrapped;
