/* options: -std=gnu11 */
/* expect: expected '(' after '__has_builtin' */
/* __has_builtin must be called, as a function-like macro would. */
#if __has_builtin
#endif
