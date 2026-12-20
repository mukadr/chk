/* options: -std=gnu11 */
/* expect: no integer type has all the values of this enum */
/* The same, in an enum with no tag. */
enum { X = -1, Y = 0xffffffffffffffffUL };
