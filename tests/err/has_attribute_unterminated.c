/* options: -std=gnu11 */
/* expect: unterminated '__has_attribute' */
/* The ')' must be on the #if's line. */
#if __has_attribute(packed
#endif
