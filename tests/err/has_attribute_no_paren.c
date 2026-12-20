/* options: -std=gnu11 */
/* expect: expected '(' after '__has_attribute' */
/* __has_attribute is used as a function-like macro is, but must be called. */
#if __has_attribute packed
#endif
