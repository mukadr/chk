/* options: -std=gnu11 */
/* expect: '__has_builtin' needs the name of a built-in, such as __builtin_expect */
/* Unlike an attribute, a built-in has no scope. */
#if __has_builtin(gnu::x)
#endif
