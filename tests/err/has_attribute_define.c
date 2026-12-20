/* options: -std=gnu11 */
/* expect: can't #define '__has_attribute': GNU C predefines it */
/* In GNU C the name is GCC's own, as __LINE__ is C's. */
#define __has_attribute(x) 1
