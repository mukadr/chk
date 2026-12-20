/* options: -std=gnu11 */
/* expect: static assertion failed: "MODULE_INFO(x, ...) contains embedded NUL byte" */
/* The kernel's check finds the NUL. */
_Static_assert(sizeof("a\0b") - 1 == __builtin_strlen("a\0b"), "MODULE_INFO(x, ...) contains embedded NUL byte");
