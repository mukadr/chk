/* expect: '__has_builtin' needs the name of a built-in, such as __builtin_expect */
/* options: -std=gnu11 */
/* The number produced by __LINE__ no longer has the macro's name. */
#if __has_builtin(__LINE__)
#endif
