/* options: -std=gnu11 */
/* expect: 'f' is declared inline without gnu_inline, which its inline declaration on line 4 has */
/* GCC: every inline declaration of a name has gnu_inline, or none does; a later one without it is an error. */
inline int f(void) __attribute__((gnu_inline));
inline int f(void) { return 0; }
