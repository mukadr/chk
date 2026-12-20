/* options: -std=gnu11 */
/* expect: static assertion failed: "must be a C string" */
/* The kernel's __must_be_cstr: an array marked nonstring is no C string. */
char buf[4] __attribute__((nonstring));
_Static_assert(!__builtin_has_attribute(buf, nonstring), "must be a C string");
