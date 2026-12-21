/* options: -std=gnu11 */
/* expect: 'f' is declared inline with gnu_inline, which its inline declaration on line 4 doesn't have */
/* GCC: gnu_inline can't come on a later inline declaration either, here after the definition. */
inline int f(void) { return 0; }
inline int f(void) __attribute__((gnu_inline));
